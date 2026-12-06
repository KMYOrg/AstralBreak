"""세션 기록(jsonl) 하나를 훑어 컨텍스트 · 연속성 지표를 뽑는다 — 읽기 전용.

쓰임(Tools/session_audit/README.md): 압축 횟수 · 직전/직후 크기, 압축 뒤 복원에서 빠진 파일,
작업 토큰(중복 줄 제거 · 서브에이전트 포함), 같은 파일 재조회 · 같은 검색 반복, 압축 뒤 사용자 첫 발화(재설명 여부를 사람이 본다).

  python -X utf8 -B Tools/session_audit/session_scan.py <세션 id 앞부분 | jsonl 경로>
         [--watch 경로조각 ...] [--dump-summaries <폴더>] [--project-dir <~/.claude/projects/...>]

주의: jsonl 형식은 Claude Code 내부 형식이라 버전에 따라 바뀔 수 있다 — 모르는 줄은 건너뛰고, 못 읽은 항목은 0 으로 나온다.
응답 하나가 내용 블록마다 여러 줄로 기록되므로(같은 message.id · 같은 usage) 토큰은 message.id 로 한 번만 센다.
"""
import argparse
import collections
import json
import pathlib
import re
import sys

DEFAULT_PROJECT = pathlib.Path.home() / '.claude' / 'projects' / 'D--UE5Projects-AstralBreak'
DEFAULT_WATCH = ['ARCHITECTURE_v0.2_DRAFT.md', 'project_asset-pipeline.md', 'STATUS.md',
                 '14_RISKS_AND_DECISIONS.md', 'progress.md', 'report.md']
TOO_LARGE = re.compile(r'Note: (.{0,260}?) was read before the last conversation was summarized, but the contents are too large')
SYS_REMINDER = re.compile(r'<system-reminder[^>]*>.*?</system-reminder[^>]*>', re.S)
TOKEN_KEYS = ('input_tokens', 'cache_creation_input_tokens', 'cache_read_input_tokens', 'output_tokens')


def resolve(arg, project_dir):
    p = pathlib.Path(arg)
    if p.suffix == '.jsonl' and p.exists():
        return p
    hits = sorted(project_dir.glob(f'{arg}*.jsonl'))
    if len(hits) != 1:
        sys.exit(f'세션을 하나로 못 정함: {arg} → {[h.name for h in hits]}')
    return hits[0]


def typed_user_text(o):
    """사람이 입력한 발화만(도구 결과 · 메타 · 압축 요약 · 명령 출력 제외). 어림 규칙이다."""
    if o.get('type') != 'user' or o.get('isMeta') or o.get('isCompactSummary'):
        return None
    c = (o.get('message') or {}).get('content')
    if isinstance(c, str):
        text = c
    elif isinstance(c, list):
        if any(isinstance(b, dict) and b.get('type') == 'tool_result' for b in c):
            return None
        text = ' '.join(b.get('text', '') for b in c if isinstance(b, dict) and b.get('type') == 'text')
    else:
        return None
    text = SYS_REMINDER.sub('', text).strip()        # 앱이 사람 발화 앞에 붙이는 알림 블록을 벗긴다
    if not text or text.startswith(('<local-command', '<command-', '<system-reminder', '<task-notification',
                                    '<side-sessions-event', '<ci-monitor-event')):
        return None
    return text


def usage_totals(path):
    seen, tot = set(), collections.Counter()
    for line in path.open(encoding='utf-8'):
        try:
            o = json.loads(line)
        except ValueError:
            continue
        if o.get('type') != 'assistant':
            continue
        m = o.get('message') or {}
        mid = m.get('id') or id(o)
        if mid in seen:
            continue
        seen.add(mid)
        u = m.get('usage') or {}
        for k in TOKEN_KEYS:
            tot[k] += u.get(k) or 0
        tot['api_calls'] += 1
    return tot


def fmt_tokens(t):
    inp = t['input_tokens'] + t['cache_creation_input_tokens'] + t['cache_read_input_tokens']
    return (f"API 호출 {t['api_calls']:,} · 입력 측 {inp:,}(새 입력 {t['input_tokens']:,} · 캐시 쓰기 "
            f"{t['cache_creation_input_tokens']:,} · 캐시 읽기 {t['cache_read_input_tokens']:,}) · 출력 {t['output_tokens']:,}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('session')
    ap.add_argument('--project-dir', type=pathlib.Path, default=DEFAULT_PROJECT)
    ap.add_argument('--watch', nargs='*', default=DEFAULT_WATCH)
    ap.add_argument('--dump-summaries', type=pathlib.Path)
    a = ap.parse_args()
    path = resolve(a.session, a.project_dir)

    models, types = collections.Counter(), collections.Counter()
    boundaries, summaries, too_large = [], [], collections.Counter()
    tool_counts, tool_chars = collections.Counter(), collections.Counter()
    reads = collections.Counter()
    watch_reads = collections.defaultdict(lambda: collections.Counter())   # 구간(압축 경계로 나눔) → 파일 → 횟수
    searches, fetches = collections.Counter(), collections.Counter()
    id2name, images, seg = {}, 0, 0
    user_msgs = []      # (구간, 시각, 글)
    first_ts = last_ts = title = None
    ctx = []            # (시각, 그 호출의 입력 측 토큰)
    seen_ids = set()

    for line in path.open(encoding='utf-8'):
        try:
            o = json.loads(line)
        except ValueError:
            continue
        t = o.get('type')
        types[t] += 1
        ts = o.get('timestamp')
        if ts:
            first_ts = first_ts or ts
            last_ts = ts
        if t == 'custom-title':
            title = o.get('customTitle') or title
        if t == 'system' and o.get('subtype') == 'compact_boundary':
            boundaries.append((ts, o.get('compactMetadata') or {}))
            seg += 1
        if o.get('isCompactSummary'):
            c = (o.get('message') or {}).get('content')
            summaries.append(c if isinstance(c, str) else json.dumps(c, ensure_ascii=False))
        if t == 'attachment' or o.get('isMeta') or t == 'user':
            for m in TOO_LARGE.finditer(line):
                too_large[m.group(1).replace('\\\\', '\\')] += 1
        txt = typed_user_text(o)
        if txt:
            user_msgs.append((seg, ts, txt))
        msg = o.get('message') or {}
        if t == 'assistant':
            if msg.get('model'):
                models[msg['model']] += 1
            mid = msg.get('id')
            if mid and mid not in seen_ids:
                seen_ids.add(mid)
                u = msg.get('usage') or {}
                ctx.append((ts, sum(u.get(k) or 0 for k in TOKEN_KEYS[:3])))
        content = msg.get('content')
        if not isinstance(content, list):
            continue
        for b in content:
            if not isinstance(b, dict):
                continue
            if b.get('type') == 'tool_use':
                name, inp = b.get('name'), b.get('input') or {}
                tool_counts[name] += 1
                id2name[b.get('id')] = name
                fp = inp.get('file_path') or inp.get('path') or ''
                if name == 'Read' and fp:
                    reads[fp] += 1
                if name in ('Read', 'Grep') and fp:
                    for w in a.watch:
                        if w in fp:
                            watch_reads[seg][f'{name} {w}'] += 1
                if name == 'WebSearch':
                    searches[(inp.get('query') or '').strip().lower()] += 1
                if name == 'WebFetch':
                    fetches[inp.get('url') or ''] += 1
            elif b.get('type') == 'tool_result':
                cc = b.get('content')
                tool_chars[id2name.get(b.get('tool_use_id'), '?')] += len(json.dumps(cc, ensure_ascii=False))
                if isinstance(cc, list):
                    images += sum(1 for x in cc if isinstance(x, dict) and x.get('type') == 'image')
            elif b.get('type') == 'image':
                images += 1

    print(f'== {path.name} ({path.stat().st_size / 1e6:.1f} MB) — {title or "(제목 없음)"}')
    print(f'기간 {first_ts} → {last_ts} · 모델 {dict(models)} · 사람 발화 {len(user_msgs)}')
    main_tok = usage_totals(path)
    print('토큰(본 세션) ' + fmt_tokens(main_tok))
    sub_dir = path.with_suffix('') / 'subagents'
    subs = sorted(sub_dir.glob('agent-*.jsonl')) if sub_dir.exists() else []
    sub_tok = collections.Counter()
    for s in subs:
        sub_tok.update(usage_totals(s))
    print(f'토큰(서브에이전트 {len(subs)}개) ' + fmt_tokens(sub_tok))
    if ctx:
        print(f'컨텍스트: 첫 호출 {ctx[0][1]:,} · 최대 {max(c for _, c in ctx):,} 토큰')

    print(f'\n압축 {len(boundaries)}회')
    for ts, m in boundaries:
        print(f"  {ts} {m.get('trigger')} 직전 {m.get('preTokens')} → 요약 {m.get('postTokens')}")
    if summaries:
        print('  요약 글자 수', [len(s) for s in summaries])
    print(f'압축 뒤 복원에서 빠진 파일(too large) {sum(too_large.values())}건')
    for f, n in too_large.most_common(15):
        print(f'  {n:3d} {f}')

    print('\n같은 파일을 3회 이상 Read')
    for f, n in reads.most_common():
        if n < 3:
            break
        print(f'  {n:3d} {f}')
    print('지정 파일 Read · Grep — 압축 구간별(구간 0 = 첫 압축 전)')
    for s in range(seg + 1):
        if watch_reads[s]:
            print(f'  구간 {s}: ' + ' · '.join(f'{k} {v}' for k, v in sorted(watch_reads[s].items())))
    rep_s = [(q, n) for q, n in searches.items() if n > 1]
    rep_f = [(u, n) for u, n in fetches.items() if n > 1]
    print(f'웹 검색 {sum(searches.values())}회(같은 검색어 반복 {len(rep_s)}개) · 웹 가져오기 {sum(fetches.values())}회(같은 주소 반복 {len(rep_f)}개)')
    for q, n in rep_s[:10]:
        print(f'  검색 {n}회: {q[:100]}')
    for u, n in rep_f[:10]:
        print(f'  주소 {n}회: {u[:100]}')

    print(f'\n그림 {images}장 · 도구 결과 글자 수(천 자)', [(k, round(v / 1e3)) for k, v in tool_chars.most_common(8)])
    print('도구 호출 상위', tool_counts.most_common(12))

    print('\n압축 직후 사람 발화(재설명이 있었는지 사람이 본다 — 구간마다 처음 2개)')
    for s in range(1, seg + 1):
        for _, ts, txt in [m for m in user_msgs if m[0] == s][:2]:
            print(f'  구간 {s} {ts}: {txt[:200]!r}')

    if a.dump_summaries:
        a.dump_summaries.mkdir(parents=True, exist_ok=True)
        for i, s in enumerate(summaries):
            (a.dump_summaries / f'summary_{i:02d}.txt').write_text(s, encoding='utf-8')
        print('\n요약 원문 →', a.dump_summaries)


if __name__ == '__main__':
    main()

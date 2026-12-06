"""이 프로젝트의 세션 기록 전체를 한 줄씩 표로 — 읽기 전용(개선 전후 기준값 비교용).

  python -X utf8 -B Tools/session_audit/sessions_table.py [--since 2026-11-26] [--title 문자열] [--project-dir …]

열: 시작 시각 · id · 크기 · 주 모델 · 첫 호출 컨텍스트(세션 시작 때 실리는 양) · 최대 컨텍스트 · 압축 횟수 ·
사람 발화 수 · API 호출 · 입력 측 토큰 · 출력 토큰 · 서브에이전트 수(토큰 포함) · 제목.
토큰은 message.id 로 한 번만 센다(session_scan.py 와 같은 규칙). 형식이 바뀌어 못 읽은 값은 0.
"""
import argparse
import collections
import json
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).parent))
from session_scan import DEFAULT_PROJECT, TOKEN_KEYS, typed_user_text, usage_totals  # noqa: E402


def row(path):
    first = mx = nb = users = 0
    ts0, title, models, seen = None, '', collections.Counter(), set()
    for line in path.open(encoding='utf-8'):
        try:
            o = json.loads(line)
        except ValueError:
            continue
        t = o.get('type')
        if t == 'custom-title':
            title = o.get('customTitle') or title
        elif t == 'system' and o.get('subtype') == 'compact_boundary':
            nb += 1
        elif t == 'assistant':
            m = o.get('message') or {}
            if m.get('id') in seen:
                continue
            seen.add(m.get('id'))
            if m.get('model'):
                models[m['model']] += 1
            u = m.get('usage') or {}
            ctx = sum(u.get(k) or 0 for k in TOKEN_KEYS[:3])
            if ctx and not first:
                first, ts0 = ctx, o.get('timestamp')
            mx = max(mx, ctx)
        if typed_user_text(o):
            users += 1
    tok = usage_totals(path)
    sub_dir = path.with_suffix('') / 'subagents'
    subs = sorted(sub_dir.glob('agent-*.jsonl')) if sub_dir.exists() else []
    sub_tok = collections.Counter()
    for s in subs:
        sub_tok.update(usage_totals(s))
    inp = sum(tok[k] for k in TOKEN_KEYS[:3])
    sub_inp = sum(sub_tok[k] for k in TOKEN_KEYS[:3])
    model = models.most_common(1)[0][0] if models else '-'
    return (ts0 or '', path.name[:8], f'{path.stat().st_size / 1e6:.1f}', model, first, mx, nb, users,
            tok['api_calls'], inp, tok['output_tokens'], f'{len(subs)}({sub_inp + sub_tok["output_tokens"]:,})', title[:50])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--project-dir', type=pathlib.Path, default=DEFAULT_PROJECT)
    ap.add_argument('--since', default='')
    ap.add_argument('--title', default='')
    a = ap.parse_args()
    rows = [row(p) for p in a.project_dir.glob('*.jsonl')]
    rows = sorted((r for r in rows if r[0] >= a.since and a.title in r[-1]), key=lambda r: r[0])
    print('시작 | id | MB | 모델 | 첫 컨텍스트 | 최대 컨텍스트 | 압축 | 발화 | API | 입력 측 | 출력 | 서브(토큰) | 제목')
    for r in rows:
        print(' | '.join(f'{x:,}' if isinstance(x, int) else str(x) for x in r))


if __name__ == '__main__':
    main()

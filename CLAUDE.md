# AstralBreak

UE 5.7.4 기반 4인 협동 액션 RPG. 런타임 모듈 1개(`Source/AstralBreak`) + 에디터 전용 UncookedOnly 모듈
`Source/AstralBreakEditor`(커스텀 애님 그래프 노드만), Lyra 아키텍처 미러
(InitState 체인 · AbilitySet · AssetManager/GameData · PawnExtension/HeroComponent 분리).

## Claude Code · Codex 공동 작업

두 에이전트의 공통 규칙은 이 파일에서만 수정한다. 아래 두 절의 도구 이름·권한·명령 형식은 Claude Code 기준이다. Codex는 `AGENTS.md`의 도구 대응을 적용한다. 안전 조건과 사용자 승인 범위는 양쪽에서 지킨다.

- 프로젝트 Skill은 `.claude/skills/<name>/SKILL.md`, 요청받은 공유 Plan은 `.claude/plans/`, 실행 로직은 `Tools/`, 공유 MCP 등록은 `.mcp.json` 한 곳에서 작성한다. 개인 설정·자동 메모리·세션 기록은 서로 복사하지 않는다.
- 새 체크아웃, Skill·MCP·Hook·도구·에이전트 설정 변경 시 먼저 `Tools/agents/README.md`를 읽고 해당 절의 연결·검증까지 변경한 세션이 맡는다. 다른 세션에서 변경을 이어받았거나 브랜치를 바꿨으면 첫 MCP 사용 전 연결 검사를 한다. 격리된 uigen LLM 단계에는 이 관리 작업을 적용하지 않는다.
- 에이전트 전환도 아래 '컨텍스트 · 압축 운영'의 재개 절차를 따른다. 상대에게 요약이 없으면 작업 영역 지도부터 시작한다. 인계 시 기존 담당 기록에 역할·브랜치·다음 행동·승인 범위와 미검증 사항을 남긴다. 전환만으로 총괄 권한이 바뀌지 않는다.
- 같은 체크아웃에서는 공통 파일을 직접 읽는다. 별도 worktree에서는 먼저 현재 루트·브랜치·커밋과 인계 기록을 대조한다. 개인 메모리에만 있는 프로젝트 결정은 담당 세션이 기존 결정 대장에 반영하고, 비공개 기록이나 토큰은 인계하지 않는다.

## 코드 탐색 규칙

- 파일 읽기는 Bash(`cat`)가 아니라 **Read 도구**를 사용할 것
- 검색은 **Grep / Glob 도구** 사용. 여러 파일을 `for` 루프나 파이프 체인으로
  순회하지 말 것
- 명령 출력을 임시 파일로 리다이렉트(`> /tmp/out.txt`)하지 말 것.
  필요하면 여러 번 나눠 읽을 것
- 여러 파일이 필요하면 Read를 병렬로 여러 번 호출할 것
- 분석 단계에서는 git 상태를 변경하지 말 것 (commit/checkout/stash 등)

## 명령 실행 규칙 (권한 프롬프트 없이 돌게)

`.claude/settings.local.json` 의 허용 규칙과 **같은 모양**으로 쓸 때만 확인 없이 돈다. 모양이 어긋나면 프롬프트가 뜨고, 그사이 사용자가 없으면 취소된다.

- 스크래치 루트 = `C:/Users/KMY96/AppData/Local/Temp/claude/D--UE5Projects-AstralBreak/` (세션 scratchpad 가 이 아래).
  작업 폴더에 들어 있어 Read · Write · Edit 도구는 확인 없이 된다.
  `mkdir -p <절대 경로>` · `cp -r D:/UE5Projects/AstralBreak/Tools/mcp/anim_gen <스크래치>/…` · 스크래치 안끼리 `cp` · `cmp`
- 읽기 전용 Bash 는 훅 `.claude/hooks/allow_readonly.py` 가 자동 승인한다(목록 안 명령만, `&&` · `|` 로 이어도 됨 —
  따옴표 안의 `|` `;` 는 연산자로 보지 않는다). `$(…)` · 백틱 · `$'…'` · 리다이렉트(`/dev/null` 제외) · 목록 밖 명령이 하나라도 섞이면 보류된다
- UI 파이프라인: `…python.exe -X utf8 -B D:/UE5Projects/AstralBreak/Tools/uigen/run_pipeline.py …`
- Python 은 `D:/UE5Projects/AstralBreak/Tools/mcp/.venv/Scripts/python.exe -X utf8 -B` 로 시작:
  `-m pytest … -p no:cacheprovider` · 스크래치 스크립트 · `-u D:/UE5Projects/AstralBreak/Tools/mcp/anim_gen_phase*_test.py …`.
  다른 사본(기준 사본 등)을 import 하려면 `-o "pythonpath=<사본 루트> D:/UE5Projects/AstralBreak/Tools/mcp"` 를 붙이고
  저장소 루트에서 돌린다(사본이 앞 — `anim_graph_mcp` 는 Tools/mcp 에서)
- 에디터 주기: `tasklist` 로 다른 에디터가 없는지 확인 →
  `D:/UnrealSource/UnrealEngine-5.7.4-release/Engine/Binaries/Win64/UnrealEditor-Win64-DebugGame.exe D:/UE5Projects/AstralBreak/AstralBreak.uproject -log -unattended`
  (백그라운드) → `…python.exe -X utf8 -B D:/UE5Projects/AstralBreak/Tools/mcp/wait_for_bridge.py 540 10` → 끝에 `quit_editor`(이것만 확인 대상 —
  더티면 거절, 테스트 경로뿐일 때만 discard) → `…/wait_for_exit.py <pid> 180 5`
- 파일 만들기는 **Write 도구**(heredoc · `>` 금지). `$VAR` · `$(…)` 대신 절대 경로를 그대로, 환경 변수 접두어
  (`PYTHONIOENCODING=…`) 대신 `-X utf8`. 명령 하나에 한 동작 — 허용 안 된 명령을 `&&` 로 섞지 않는다
- `rm` · `mv` 는 계속 확인 대상이다. 스크래치도 지우지 말고 새 폴더 이름(`…2`, `…3`)을 쓰고, `-B` · `no:cacheprovider` 로
  지울 캐시를 만들지 않는다. 일회성 파일 정리는 끝에 목록 → 사용자 승인 → 휴지통

## 작업 영역 지도 — 이어받을 때 읽는 순서

| 영역 | 1 지금 상태 · 다음 작업 | 2 결정 · 배제한 접근 | 3 설계 원문 | 4 실험 · 검증 증거 |
| :--- | :--- | :--- | :--- | :--- |
| 에이전트 연결 | `Tools/agents/README.md`의 검증 기록과 현재 bridge 검사 결과 | 같은 문서의 자산별 변경 방법 | `Tools/agents/bridge.py` | `Tools/agents/test_bridge.py` |
| AssetPipeline | `AssetPipeline/AssetPipeline_Docs/STATUS.md` | 같은 폴더 `docs/14_RISKS_AND_DECISIONS.md` 결정 대장 | `…/docs/review/ARCHITECTURE_v0.2_DRAFT.md` §0 ~ 10 | `AssetPipeline/poc/<poc>/R<시각>/`(`progress.md` · `report.md` — Git 밖 · 이 PC) |
| 그 밖(게임 M1 ~ M8 · uigen · AnimBP · 애니 생성 · StateTree) | 메모리 색인의 해당 항목 → 그 본문이 가리키는 문서 | 〃 | `Docs/Design/*.md`(기획 원문 `game-plan.md`) | 커밋 · 자동 테스트 · 각 도구의 결과 폴더 |

큰 문서(설계 초안 · Docs/Design 의 큰 설계 · 큰 메모리 · report)는 통째로 읽지 않는다 — 절 제목 · 키워드를 Grep 해서 필요한 부분만.

새 영역을 시작하거나 기존 영역을 진행하다 영속적인 상태 관리가 필요해지면, 그 영역의 기존 문서 구조 안에서 `STATUS.md` 와 결정 기록의 위치를 정하고 위 표에 한 줄 등록한다(그 영역은 '그 밖' 줄에서 뺀다). 기존 문서와 겹치게 새로 만들지 않고, 단순 질문 · 짧은 일회성 작업에는 상태 파일을 강제하지 않는다(2026-12-03 사용자).

## 정보 원본 규칙

- 정보 하나에 원본은 하나다. 다른 곳은 경로 · 절 번호 · ID 로만 가리키고 값 · 결론을 옮겨 적지 않는다.
- 현재 상태 = 영역 `STATUS.md`(덮어쓰기) · 실행 하나의 진행 = 묶음 `progress.md` · 결정 · 사용자 요구 · 배제한 접근 = 결정 대장 · 설계 = 설계 본문 · 실험 결과 = 묶음 `report.md` · 사용자 개인 선호 · 교정 = 메모리 feedback.
- 메모리의 project 항목과 색인 줄은 포인터와 저장소에 둘 수 없는 것만 적는다(작업 이력 · 결과 수치는 적지 않는다).
- **갱신 책임**: `STATUS.md` · 결정 대장은 그 영역의 총괄 세션만 고친다(총괄이 없으면 그 영역을 맡은 단독 세션). 단위 세션은 자기 묶음(`progress.md` · `report.md`)만 쓰고 고칠 것은 보고로 넘긴다. 고치기 직전에 다시 읽고 바뀐 부분만 고친다.
- **기록 시점(사건 기준 · 주기 기록 없음)**: 사용자 결정 · 정정 직후 → 결정 대장 / 의미 있는 중간 단계 완료 · 중요한 상태 변경 · 인계 · 사용자 답을 기다리며 멈출 때 → 단위는 `progress.md`, 영역은 `STATUS.md`.
- 기록 길이(`STATUS.md` 60줄 안팎 · 색인 한 줄 약 200자)는 권장 목표다 — 중요한 정보를 지우면서까지 맞추지 않는다.

## 컨텍스트 · 압축 운영

- 자동 압축 · 유휴 압축 설정은 사용자 몫이다(값의 원본 = `~/.claude/settings.json`). 수동 압축이나 새 세션을 주기 · 개수로 강제하지 않는다 — 지금 세션으로 정상적으로 이어 갈 수 있으면 잇고, 작업 특성과 실제 컨텍스트 상태를 보고 새 세션이 낫다고 판단될 때만 제안한다.
- 압축 · 재개 뒤 복구: 요약 → 이 지도 → 그 영역 `STATUS.md` → 필요하면 결정 대장 · 묶음 `progress.md`. 상태 파일이 git 상태 · 실제 산출물과 어긋날 수 있으면 대조하고, 어긋나면 상태 파일을 고친다.
- 총괄 세션에는 핵심 결과 · 근거 · 검증 상태 · 산출물 경로를 넘긴다. 품질 판단 · 기술 결정에 필요한 원본 증거(렌더 · 측정 원본)는 요약으로 대신하지 않고 경로로 직접 연다.
- 개선 효과 측정: `Tools/session_audit/`(세션 기록 훑기 — README 에 개선 전 기준값).
- 다른 영역의 정리는 따로 대규모로 하지 않는다 — 각 영역을 작업하는 세션이 그때 알게 된 것으로 이 규칙에 맞춰 점진적으로 옮긴다(갱신 책임 · 사용자 승인 정책은 그대로). 압축 설정 변경 · 새 Hook · 별도 관리 체계는 실제 운영에서 문제가 관찰될 때만 검토한다(2026-12-02 사용자).

## Compact Instructions

압축 요약에 반드시 남길 것:
1. 사용자 승인 · 금지 · 정정의 원문과 그 범위
2. 지금 작업 영역 · 그 `STATUS.md` 경로 · 진행 중인 묶음(`progress.md`) 경로와 단계
3. 미커밋 · 미정리 · 되돌려야 할 상태(바꿔 둔 시험 애셋 · 띄워 둔 에디터 등)
4. 사용자 답을 기다리는 질문
5. 압축 뒤 다시 읽을 파일과 절(큰 문서는 절 번호)

수치 · 로그 · 그림 판독 내용은 결론과 파일 경로만 남긴다.

# AstralBreak 에이전트 연결

공통 원본 위치·기록 책임·압축 절차는 루트 CLAUDE.md 참조. AGENTS.md는 Codex 진입점이다. 프로젝트 루트에서 실행한다. 브리지는 Python 3.11 이상 표준 라이브러리만 쓴다. 새 체크아웃에 venv가 없으면 아래 실행 파일을 `py -3.11` 등 설치된 Python으로 바꾼다. MCP 실행에는 별도로 해당 체크아웃의 venv가 필요하다.

## 최초 연결과 변경 검증

```powershell
Tools/mcp/.venv/Scripts/python.exe -X utf8 -B Tools/agents/bridge.py
# 누락·차이가 있고 적용 대상을 검토한 경우에만
Tools/mcp/.venv/Scripts/python.exe -X utf8 -B Tools/agents/bridge.py --apply
Tools/mcp/.venv/Scripts/python.exe -X utf8 -B Tools/agents/bridge.py
codex mcp list --json | ConvertFrom-Json | Select-Object name,enabled
```

- 먼저 변경된 .mcp.json의 실행 파일, 인자, 출처와 로컬 비활성 목록을 검토한다. --apply는 현재 체크아웃에만 연결을 만들고 생성한 설정만 교체한다. 인자 없는 검사는 읽기 전용이다. 둘은 독립적으로 처리되며 한쪽이라도 실패하면 종료 코드가 1이다. OK는 경로와 설정이 일치한다는 뜻이다. 서버 기동·에디터 연결을 보장하지 않는다.
- 새 체크아웃·worktree마다 한 번 적용한다. 연결이 보호되면 소유자가 일반 터미널에서 실행한다. 권한을 넓히거나 기존 폴더를 지우지 않는다. 충돌·수동 편집·.new 잔여물은 먼저 소유자와 대조한다. 자동 병합하지 않는다.
- Skill 변경 후 검사한다. MCP 등록·로컬 비활성 목록·실행 경로·의존물·브랜치 변경 시 검사하고 차이가 있으면 검토 뒤 적용한다. 상시 감시나 Git 훅은 없다. 현재 세션에 목록이 남아 있으면 새 세션에서 재확인한다. Codex 앱과 CLI는 설정 접근 범위가 다를 수 있다. 신뢰되지 않은 프로젝트에 신뢰를 자동 부여하지 않는다.
- 회귀 검사는 `Tools/mcp/.venv/Scripts/python.exe -X utf8 -B -m pytest Tools/agents/test_bridge.py Tools/uigen/tests/test_llm.py -p no:cacheprovider -q`로 수행한다.
- 검사 실패 시 기존 TOML은 남을 수 있다. 설정 불일치가 해소될 때까지 해당 MCP 호출을 멈춘다. 생성 파일 해시는 수동 편집을 찾는 용도다. 스크립트 내용이나 신뢰를 검증하지 않으므로 브랜치 전환 때 실행 대상의 변경분도 확인한다. 목록에는 이름과 활성 여부만 출력하고 원시 JSON을 기록하지 않는다.

## 자산별 변경 방법

| 대상 | 변경과 확인 |
| --- | --- |
| Skill | 공통 폴더에 소문자·숫자·하이픈 이름으로 생성한다. Claude 예약명 synced는 제외한다. YAML 첫 부분에 폴더와 같은 name, 한 줄에서 시작하는 description을 쓴다. Codex의 .agents/skills는 Windows Junction으로 원본을 가리킨다. 링크를 Git에 넣지 않는다. 브리지는 헤더 형식만 검사한다. 두 CLI 목록과 안전한 입력 실행을 별개로 검증한다. 전용 권한·fork·동적 셸 지시 등은 공통 Skill에 의존성으로 넣지 않는다. |
| Plan | 기존 11개는 과거 설계·인계 자료다. 현재 상태와 대조한다. 내장 Plan 모드·홈 plans·대화 계획은 개인 초안이다. 공유가 요청된 경우 양쪽 모두 저장소 원본을 직접 편집한다. |
| MCP | 공유 추가는 양쪽 모두 원본 JSON에서 한다. CLI의 전역 add는 공유되지 않는다. 로컬 TOML은 파생물이다. 현재 변환기는 프로젝트 venv Python + Tools/ 또는 AssetPipeline/ 아래 상대 .py 경로, 선택적 -X utf8 -B, 브리지 포트와 asset-blender 세션 경로만 받는다. 새 형식은 출력에 인증값이 없는지 확인하고 변환기·테스트를 같이 갱신한다. Claude 전용 tripo, Codex 전역 node_repl, OAuth·인증·개인 등록은 이관하지 않는다. |
| Hook | 현재 로컬 PreToolUse/Bash는 .claude/hooks/allow_readonly.py가 tool_input.command를 해석해 allow 또는 무응답을 돌려준다. Codex에 자동 승인으로 연결하지 않는다. 새 공통 검사는 Tools에 두고 실제 필요한 런타임만 이벤트·입력·차단 결과·타임아웃을 따로 매핑하고 허용·거부·오류를 시험한다. 설정과 신뢰 변경은 사전 승인 대상이다. |
| Tool | 업무 로직과 CLI·테스트를 함께 유지한다. Tools/ue_exec.py와 Tools/lib, Tools/scripts는 에디터 연결과 실행 대상을 먼저 확인한다. Tools/uigen/core/llm.py의 Claude 전용 제한 호출과 claude_ctx 격리를 유지한다. Tools/session_audit는 Claude JSONL 전용이다. |
| 새 기능 | 기존 공통 파일 직접 활용 → 형식 차이가 있을 때만 얇은 변환 → 전용 명령·서브에이전트·규칙·플러그인은 런타임별 관리 순으로 판단한다. 대화 재개 ID·자동 압축·개인 메모리·권한은 변환하지 않는다. |

## 검증 기록 · 2026-12-18

- feat/AutoAnimTripo의 기본 체크아웃에서 Claude Code 2.1.351의 초기화 응답과 Codex CLI 0.166.0 및 앱 내장 0.178.0-alpha.5의 app-server skills/list로 기존 5개를 확인했다. 별도 임시 폴더에서 원본과 Junction 양쪽으로 만든 시험 Skill 2개도 새 프로세스 3개에 모두 표시됐다. 모델에 명령을 보내지는 않았다.
- 두 Codex의 mcp list에서 프로젝트 4개 모두 비활성이다. UE 서버 3개는 로컬 설정으로 비활성이고 asset-blender는 세션과 기본 외부 모듈이 없다. UE 서버를 개별 stdio 프로세스로만 실행해 initialize와 tools/list를 확인했다. anim-graph 41개, anim-gen 9개, state-tree 9개다. 설정을 활성화하거나 에디터 도구를 호출하지 않았다.
- 회귀 테스트는 임시 체크아웃·서버 등록 변환·기존 Bash 훅 입력과 출력·가짜 Claude CLI를 이용한 uigen 호출을 검사한다. Windows에서 임시 Junction 생성 권한이 필요하다. Hook이 실제 Claude 세션에서 발동하는지, 앱 UI 재시작, 두 모델의 문서·Plan 편집과 Skill 실행, 실제 압축 복구·별도 Git worktree는 미검증이다.
- 다음 실제 인계 때 이전 세션의 담당 문서와 요청된 Plan의 변경분을 새 세션에서 읽고 브랜치·승인 범위·다음 행동을 대조한다. 반대 방향으로도 확인한다. 압축 직후에도 같은 대조를 한다. 시험을 위해 실제 STATUS나 결정 대장을 수정하지 않는다.

## MCP와 작업 트리 주의점

- 새 worktree에는 .claude/settings.local.json이 없을 수 있다. 없으면 생성 TOML은 모두 비활성화한다. 있으면 disabledMcpjsonServers를 제외한 지원 서버가 등록 대상이다. 개인 허용 규칙을 복사하지 않는다. Claude 자체의 승인 여부와 Codex 등록은 별도로 확인한다.
- anim-graph-mcp, anim-gen-mcp, state-tree-mcp의 UE 연결은 Tools/mcp/README.md 참조. widget_mcp는 서버 구현만 있으며 현재 공유 등록에 없다. asset-blender는 Git 밖의 PoC 스크립트와 임시 외부 모듈에 의존한다. STATUS의 ‘이 PC 의 의존물’을 확인한다. 세션 경로만 전달하고 로그 호출자는 codex_session으로 구별한다. 세션 파일 존재만으로 유효성을 판단할 수 없다. 복원 뒤 재적용하고 initialize와 tools/list부터 확인한다.
- 체크아웃별 venv·PoC 증거·개인 설정은 Git이 전파하지 않는다. 절대 경로가 든 기존 Skill과 에디터·Blender 세션은 원래 작업 트리를 가리킬 수 있으므로 실행 전 실제 루트와 대상 프로세스를 대조한다. 별도 worktree로 미커밋 문서가 넘어가지 않는다. 브랜치 간 반영은 기존 Git 절차를 따른다.
- Claude의 자동 메모리는 같은 저장소의 worktree 간 공유될 수 있고, 루트 Skill 폴더가 없으면 기본 체크아웃으로 돌아갈 수 있다. Codex도 신뢰된 프로젝트의 설정과 실제 목록을 확인한다. 경로가 다르면 기본 체크아웃의 링크·TOML을 복사하지 말고 해당 트리의 원본부터 확인한다.
- 복구할 때는 변경 전 Git 버전과 해당 변경분만 비교한다. 로컬 연결은 대상이 원본과 같은 Junction인지, 설정은 생성 헤더·내용이 맞는지 확인하고 승인 후 연결 자체와 생성 파일만 해제한다. 연결 안의 파일을 삭제하면 원본이 손상된다.

[Codex 지침](https://developers.openai.com/codex/guides/agents-md/) · [Skills](https://developers.openai.com/codex/skills/) · [MCP](https://developers.openai.com/codex/mcp/) · [Hooks](https://developers.openai.com/codex/hooks/) · [Claude 지침](https://code.claude.com/docs/en/memory) · [Skills](https://code.claude.com/docs/en/skills) · [MCP](https://code.claude.com/docs/en/mcp) · [Hooks](https://code.claude.com/docs/en/hooks)

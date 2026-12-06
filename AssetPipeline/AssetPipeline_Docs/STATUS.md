# AssetPipeline — 지금 상태

마지막 갱신: 2026-12-04 · 갱신한 곳: 총괄 세션(PoC-9 절 · 시험 능력 복제본 상태 · 스크래치 도구 줄만 — 근거는 PoC-9 `progress.md` 12-04 절들이고 **총괄이 애셋 · 세션 기록으로 다시 확인한 것은 아니다**) · 그 밖은 12-02 컨텍스트 관리 검토 세션 작성본 그대로

> **이 파일은 '지금'만 적고 덮어쓴다**(경과는 쌓지 않는다). 다른 정보의 원본:
> 결정 · 사용자 요구 · 배제한 접근 · 미검증 = [`docs/14_RISKS_AND_DECISIONS.md` 결정 대장](docs/14_RISKS_AND_DECISIONS.md) ·
> 설계 = [`docs/review/ARCHITECTURE_v0.2_DRAFT.md`](docs/review/ARCHITECTURE_v0.2_DRAFT.md) §0 ~ 10(§11-x 는 PoC 결과 — 통째로 읽지 말고 절 제목을 Grep) ·
> 실행 하나의 진행 = 그 묶음의 `progress.md` · 결과 = 묶음 `report.md`.
> **갱신 책임**: 총괄 세션(지금 = [애니메이션 생성 파이프라인 구조](#local_34c5bf4e-83d0-44d3-b104-9061e4899c6a) · 총괄이 없으면 AssetPipeline 을 맡은 단독 세션)만 고친다. 단위 세션은 자기 묶음만 쓰고 보고로 넘긴다.
> **갱신 시점**: PoC · 단위의 의미 있는 단계가 끝났을 때 · 중요한 상태가 바뀌었을 때 · 세션을 인계할 때 · 사용자 답을 기다리며 멈출 때.
> 여기 적힌 것과 git · 묶음 · 애셋의 실제 상태가 다르면 실제가 맞다 — 확인하고 이 파일을 고친다.

## 단계

- PoC 시리즈 진행 중. 끝난 것: PoC-0 · 1 · 2 · 4a · 4b · 4c · 6a(준비 · 채점) · 3c 최소형 · 3 · 3b · 3b 후속 · 3c 수치 판 · 무기 판 · 한 시점 판 · 6b · 6b 후속 · 7a · 7b · 7b 후속 · 8 — 결과 = 설계 §11-1 ~ §11-23(절 제목에 묶음 경로).
- 새 클립의 품질을 올리는 경로는 아직 선 것이 없다(맨손 제작 4c · 글 바탕 PoC-8 모두 사람 판정 미통과) — 지금의 중심 질문, 영상 바탕(PoC-9)이 첫 시도.

## 진행 중 — PoC-9 (첫 End-to-End)

- 묶음 `AssetPipeline/poc/poc9/R20261202_0811/` — 이어받을 때 **`progress.md` 맨 위 갱신 절부터**(기다리는 것 · 다시 돌리는 법 · 시험 능력 복제본 상태). B1 결과 = `report.md`.
- 세션: [poc-9-e2e](#local_3960b3db-6575-4096-9c73-61a97b34eee4)(B0 · B2 · B3) · 그 아래 [poc9-b1-video](#local_ec3a0f70-715a-4a29-b711-b492272ccb8b)(B1). 둘 다 사용자 답 대기로 멈춤(12-04 22:50).
- 확정 입력 = 결정 대장 D-21 · D-22. **B1 의 입력은 단위 세션에서 사용자 지시로 바뀌었다**(`progress.md` 11:45 절 · `b1_video_input.md` — 대장 반영은 PoC-9 가 끝나 세션 기록으로 원문을 확인한 뒤).
- 상태 한 줄: 바탕 B0 · B2 · B3 수정 전 평가 끝 · **사람 판정 1 은 아직 답 없음** / B1 은 ① ~ ④ 뒤 사용자가 게임에서 보며 짚은 것을 차례로 고쳐(몸 떨림 3b → 착지 뒤 낫 떨림 3e → 1.5 ~ 2.0초 낫 출렁임 3f → 1.32 ~ 1.48초 낫 끄덕임 3g — 사용자가 눈으로 찾고 세션이 그 구간만 고치는 일이 네 번째) **가장 새 판 = `Edit3g/B1_3g_edit`(3g 의 1.35 ~ 1.5초 낫 움직임은 사용자 "괜찮음")**. 12-04 22:50 총괄 요청으로 구간별 수정을 멈추고 전 구간 검사 + 재검토안을 냄(`report.md` 4-7절) — **기다리는 답 = (다) 예비 끝 ~ 착지를 한 번에 재저작 / (라) 여기서 멈춤 · 기준안을 쓸지** · 그 밖에 ①②③ 비교 판정 · 버팀 중 날 회전 / 끝 자세 방향 / 옆 루트 이동 / 발 · 일회성 파일 정리도 답 없음 — 목록은 `progress.md` 맨 위 절들.
- **되돌려야 할 상태 없음(12-04 22:15 · 사용자 "되돌리기")**: 시험 능력 복제본 `GA_Hero_BasicAttack_Melee_PoC7b` 의 1타는 PoC7bFix 로 원복됐다고 `progress.md` 22:15 절에 적혀 있다(값은 같고 파일 바이트만 시작값과 다름 — 총괄 재확인은 PoC-9 가 끝난 뒤). 게임에서 다시 보려고 바꾸면 그 절차 · 실제 값은 `progress.md` 맨 위 절.
- PoC-9 가 끝나면(총괄): 묶음 + 세션 기록 재확인(유료 0 · 내려받기 승인 순서 · 해시 · 시험 능력 복제본 원복 · 사람 판정 원문 · `plan.json` 이 첫 바탕 작업보다 앞인지 · `changes.jsonl`) → 설계 §11-25 → 결정 대장 · 이 파일 갱신.

## 사용자 결정 · 확인 대기 (PoC-9 밖)

| 무엇 | 근거 |
| :--- | :--- |
| PoC 시리즈 종합 정리를 할지 | 메모리 아카이브(설계 절 없음) |
| 4c 1타가 제자리인 것(루트 본 이동 키 없음)을 고칠지 | §11-21 |
| 7a 새 캐릭터를 게임에 세울지 | 메모리 아카이브(설계 절 없음) |
| 실행기(`job.py` 등)가 에디터를 스스로 띄우고 내리는 것을 허용할지 | §11-19 '알려 둘 것' ① |
| 단위 세션의 우회 실행(스크래치 실행기 · 서버 모듈 변수 교체 · 스크립트로 Tool 호출)을 지시문에서 막을지 | §11-14 · 묶음 `poc3c_weapon/R20261130_1205/report.md` · 메모리 아카이브 |
| 참고 영상 입력 요건 = 카메라 값을 아는 두 시점으로 둘지 — PoC-9 준비 질문에 사용자는 '두 시점' · '막대가 보이게'로 답했다(결정 대장 D-23). 외부 영상은 대개 한 시점이라, 이 답을 일반 입력 요건으로 둘지는 아직 안 정함 | §11-16 · §11-24 '사용자 답' 표 |
| Tripo 정식 경로(Studio MCP ↔ OpenAPI · ADR) | §11-17 · 결정 대장 D-20 |
| 새 캐릭터에 운영 클립: 리타깃 길 ↔ 스켈레톤 공유 길(`SKEL_UE5_F` 설정 변경 또는 관절 비율 맞추기) | §11-18 |
| 지표의 무기 끝 정의 · 관절 지표 세계 좌표판을 고칠지 | §11-15 · §11-16 |
| 재생 관문 정의 개정(위팔 배수 · 디딘 발 높이 p95 ≤ 3 cm) | §11-19 |
| 사람 판정: 6b 후속 비교 시트 · 7a 비교 시트 — 볼 파일 · 볼 곳 = 묶음 `poc6b_rt/R20261201_0009/report.md` '사람 판정' 줄 · `poc7a/R20261201_0807/report.md` 8절 | §11-18 · §11-19 · §11-23 판정표 |
| 4c 클립: 11-27 사용자 판정 '다듬기 필요'는 받음 — 다듬기 시험을 할지 · 구체 지적은 아직 없음(그 뒤 12-01 게임 안 판정 · PoC-9 로 대신하게 됐는지도 안 정함) | §11-6 · §11-21 '사람 판정' |
| 운영 낫 파지(소켓 · `AttachOffset` · 손가락 자세)를 고칠지 — 게임 데이터 | §11-23 · 결정 대장 D-11 · 손댈 데이터 위치(부착 경로) = 묶음 `poc3c_weapon/R20261130_1205/report.md` |
| SAM License(GEM-X): ① 총기 문구 판단(D-3 — 지금 입력엔 총기 없음) ② 연구 공표 표기 — 포트폴리오 문서에 결과를 실으면 표기를 넣을지(D-5) | §11-11 · `docs/review/VIDEO_EXTRACTOR_SURVEY.md` §6 |
| `.mcp.json` 의 `asset-blender` 가 Git 밖 묶음 스크립트와 스크래치 저장소(아래 의존물)를 가리킴 — **main 에 합치기 전 정리 필요**(재현성 작업) | §11-4 |
| 스크래치(임시 폴더)에 둔 외부 도구(`poc1_ext` · `poc2_ext` · `poc4c_ext`)를 지워지지 않는 위치로 옮길지 — 12-04 에 실제로 지워져 Blender 연동이 끊겼다 | PoC-9 `progress.md` 12-04 13:10 절 |
| 표준 지표에 넣을지: ① 몸 떨림(위치 고주파 성분) ② 무기 회전 경로의 걸은 각 ÷ 곧은 각 · 방향 되돌아선 횟수 ③ 구간 경계의 보정 전환 — 셋 다 B1 에서 자동 검사를 통과한 뒤 사용자가 눈으로 먼저 찾음. B1 세션의 전 구간 검사(총괄 미확인): ① 만 운영 클립으로 기준을 세울 수 있고 ② 는 운영 클립 값이 더 커 문턱값이 못 됨(목록 · 전후 비교용) ③ 은 원인 찾기용 · 운영 덤프가 셋뿐이라 기준값은 잠정 | PoC-9 `report.md` 7절 7 · 8항 · 4-2 ~ 4-7절 · `progress.md` '총괄에 넘길 것' |
| PoC-5(AI 영상 생성)는 미루기 권고 · 비용 미승인 | §11-24 · 메모리 아카이브 |
| Tripo 실제 차감 확인: 6b 35(사용자 확인 끝) · 7a 참조 35 · PoC-8 참조 40 ~ 80(둘은 확인 대기 — Studio › Usage History) | §11-17 · §11-19 · §11-23 |

## 저장소 · 작업 트리 (커밋은 사용자)

- **미커밋**: 설계 v0.2 §11-19 ~ §11-24(+641줄) · 이 파일 · 결정 대장 절 · `Tools/session_audit/` · 루트와 이 폴더의 CLAUDE.md 갱신(12-02). **커밋은 지금 진행 중인 작업이 끝날 때까지 보류**(12-02 사용자).
- **추적 안 됨 — 지우지 말 것**: `Content/Animation/Test/AssetPipeline/`(PoC7a `final2` · `source` · `vesper4c` / PoC7b `ability` · `equipment` / PoC7b 후속 `vesper4c_fix` / PoC9 `b1` · `base`) · `Source/AstralBreakEditor/Private/Tests/AstralPoC7bMontagePieTests.cpp`(시험 `AssetPipeline.PoC7b.MeleeJudge` · 콘솔 `AssetPipeline.PoC7b.Equip [test|control]` — 사용자 눈 확인용. 시험 능력 복제본의 1타는 평소 `AM_Vesper_Sickle_OverheadChop_PoC7bFix` — PoC-9 중에는 바뀔 수 있으니 위 'PoC-9' 절 참고). 되돌리기 = 묶음 `poc7b/R20261201_1318/report.md` 8절(cpp + 폴더 삭제 뒤 에디터 모듈 Dev · DebugGame 재빌드) · 고친 판 폴더를 지우려면 먼저 능력 복제본을 원래 몽타주로(`poc7b/R20261201_1637/report.md` 5절).
- **Git 밖(이 PC 에만)**: `AssetPipeline/poc/` 전체(약 9.4 GB · `.gitignore`) — 결정 대장 근거의 묶음이 여기 있다. `.mcp.json` 의 `asset-blender` 가 이 안의 `poc3c_prep/R20261128_1211/scripts/ap_mcp_server.py` 를 띄운다(재현성 별도 작업 · main 머지 전 정리 필요).
- **이 PC 의 의존물**(스크래치 = `C:/Users/KMY96/AppData/Local/Temp/claude/D--UE5Projects-AstralBreak/`): GEM-X `D:\AnimGenModels\GEM-X\`(약 9 GB · 남김) · Blender 세션 파일 스크래치 `ap_blender_session.json` · UE 요청 폴더 스크래치 `poc4a_R20261127_0816/ue_cmd`(**지우면 안 됨**) · **스크래치 `poc1_ext/`(Claude Blender Integration 저장소 · 전용 Blender 사용자 폴더 `blender_user_poc1`) · `poc2_ext/`(`fbx_inspect.py`) · `poc4c_ext/`(keyframe-coach — audit 재실행)** — `ap_mcp_server.py` 27행 · `ap_paths.py` 27 · 35 ~ 39행이 쓰므로 **지우면 asset-blender MCP · Blender 기동이 깨진다**(12-04 10:42 에 `poc1_ext/` · `poc2_ext/` 가 임시 폴더 정리로 실제 비워졌다 — `poc1_ext/` 는 사용자 "다시 받아 설치"로 같은 커밋 67b1ddb7 로 복원 · 기록 = PoC-9 묶음 `env/blender_tool_restore_1204.json` / `poc2_ext/` · `poc4c_ext/` 가 지금 있는지는 미확인) · PoC-9 스크립트 작성본 스크래치 `poc9_R20261202_0811/`.
- **기동 방법**(지금 쓰는 판 — `.mcp.json` 이 가리키는 묶음과 같은 곳): Blender = `AssetPipeline/poc/poc3c_prep/R20261128_1211/scripts/step_launch.py` 사본을 스크래치에 만들어 띄움 · 에디터 안 Python = `-ExecutePythonScript=…/poc3c_prep/R20261128_1211/scripts/ue_boot.py`(+ 값 줄을 읽으려면 `-stdout -FullStdOutLogOutput`) · `asset-blender` MCP 는 새 세션에서 `/mcp` 로 켬(서버 모듈을 고치면 다시 연결). 실제 명령 예 = PoC-9 `progress.md`. 묶음에 남긴 재확인 · 채점 스크립트 사본(예: `poc6a/grading/scripts/`)은 안의 경로가 스크래치 기준이라, 다시 쓰려면 스크래치로 복사.
- **지우지 말 것**: 4c 묶음의 `workspace/checkpoints`(사용자가 남기라고 함) — 다른 묶음의 체크포인트도 headless 재실행 입력이라 아래 정리 후보로만 둔다(기록 `AssetPipeline/poc/cleanup_master_20261129.json`). 그 11-29 정리로 묶음의 입력 사본 · 복원 사본은 지워졌다 — 재실행하려면 다시 복사(각 `manifest.json` 은 정리 전 상태).
- 외부 계정: Tripo Studio 에 6b 모델 2 · 내보내기 1 이 남아 있음(7a · PoC-8 생성물은 기록 없음).
- 정리 후보(승인 전): 4c 밖 체크포인트 약 2.7 GB · 스크래치 `poc3c_grade/` · `poc4b_grade/` · `poc4c_grade/`. 스크래치 `poc3c_weapon/` · `poc1_R20261126_2345/` · `poc2_R20261127_0029/` 는 용도 미확인(지금 기동 스크립트 `poc3c_prep` 판은 참조하지 않음 — 위 `*_ext/` 와 다름).

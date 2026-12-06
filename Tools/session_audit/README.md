# session_audit — 컨텍스트 · 작업 연속성 측정 (읽기 전용)

세션 기록(`~/.claude/projects/D--UE5Projects-AstralBreak/*.jsonl` — 이 PC 에만 있다)을 훑어 개선 전후를 견준다.
측정 시스템이 아니라 두 스크립트다. 기록 형식은 Claude Code 내부 형식이라 버전이 바뀌면 일부 값이 0 으로 나올 수 있다.

```
D:/UE5Projects/AstralBreak/Tools/mcp/.venv/Scripts/python.exe -X utf8 -B D:/UE5Projects/AstralBreak/Tools/session_audit/sessions_table.py --since 2026-11-26
D:/UE5Projects/AstralBreak/Tools/mcp/.venv/Scripts/python.exe -X utf8 -B D:/UE5Projects/AstralBreak/Tools/session_audit/session_scan.py <세션 id 앞 8자> [--watch STATUS.md …] [--dump-summaries <스크래치 폴더>]
```

## 무엇을 보나

| 확인할 것 | 어디서 |
| :--- | :--- |
| 작업당 토큰 · 사용량 | 두 스크립트의 API 호출 · 입력 측(캐시 읽기 / 쓰기 / 새 입력) · 출력 · 서브에이전트 토큰. 금액은 모델 단가가 바뀌므로 계산하지 않는다(앱 `/usage` 와 함께 본다) |
| 압축 · 복원 | `session_scan` 의 압축 직전 / 요약 크기, 복원에서 빠진 파일(too large) |
| 불필요한 재조회 · 반복 조사 | `session_scan` 의 '같은 파일 3회 이상 Read', 압축 구간별 지정 파일 Read · Grep, 같은 검색어 · 주소 반복 |
| 압축 · 세션 변경 뒤 재설명 | `session_scan` 의 '압축 직후 사람 발화' — 이미 정한 것을 사용자가 다시 설명했는지 사람이 읽고 판단 |
| 상태 기록에 드는 비용 | `session_scan --watch STATUS.md 14_RISKS_AND_DECISIONS.md progress.md` 의 해당 파일 Read · Grep 수 + Edit 횟수(도구 호출 상위) |
| 결정 · 제약 준수, 결과 품질, 완료 시간 | 자동 측정 없음 — 단계 끝 보고의 사용자 정정 · 되돌림 횟수와 `sessions_table` 의 기간으로 사람이 본다 |

**판정 원칙**: 컨텍스트 크기나 압축 횟수가 줄어든 것 자체는 성공이 아니다. 같거나 나은 결과 품질에서 전체 토큰 · 사용자 개입(재설명 · 정정)이 줄었는지를 본다.

## 개선 전 기준값 (2026-12-02, 상태 파일 · 결정 대장 도입 직전)

AssetPipeline 총괄 세션 `88121e26`(Fable 5.2 · 11-26 ~ 12-02):

- 압축 8회(자동) · 직전 216k ~ 772k · 요약 1.5만 ~ 1.9만 토큰 · 압축 직후 컨텍스트 약 98k ~ 120k
- 복원에서 빠진 파일: 설계 초안 `ARCHITECTURE_v0.2_DRAFT.md` 7회 · 상세 메모리 `project_asset-pipeline.md` 7회(8회 압축 중 7회) · PoC report 5개 각 1회
- 재조회: 설계 초안 Read 43회 · Grep 34회, 상세 메모리 Read 12회 · Grep 18회, MEMORY.md Read 4회
- 웹 검색 22회 중 같은 검색어 반복 4개 · 그림 84장 · 도구 결과 중 Read 약 1,050만 자
- 토큰: API 호출 594 · 입력 측 약 1.95억(캐시 읽기 1.87억) · 출력 약 119만 · 사람 발화 74

단위 세션(같은 날 기준, 압축 · 발화 · 입력 측 / 출력):

| 세션 | 압축 | 발화 | 입력 측 | 출력 |
| :--- | ---: | ---: | ---: | ---: |
| PoC-7a `d960c829` | 0 | 2 | 1.05억 | 30만 |
| PoC-7b `1a661fb6` | 1 | 3 | 0.47억 | 29만 |
| PoC-8 `d92aba8d` | 0 | 12 | 0.37억 | 17만 |
| PoC-9 `58655f96` | 0 | 5 | 0.78억 | 23만 |
| PoC-9 B1 `7a2bf818` | 2 | 2 | 0.44억 | 27만 |

세션 시작 때 실리는 양(첫 호출 컨텍스트): 4 ~ 8월 34k ~ 44k → 11 ~ 12월 87k ~ 91k(대부분 앱 시스템 프롬프트 · 도구 정의, 프로젝트 몫은 CLAUDE.md · MEMORY.md).
메모리 색인 `MEMORY.md` 17,964바이트(로드 한도 25KB) · AssetPipeline 줄 4,533자.

# AstralBreak · Codex

Claude Code와 함께 사용하는 저장소다. 작업 전 루트 `CLAUDE.md`를 읽고 공통 지침으로 적용한다. 압축·재개 때도 해당 파일의 지도와 복구 절차를 따른다. 작업 경로 아래로 진입할 때 그 경로의 하위 `CLAUDE.md`도 확인한다(특히 AssetPipeline/AssetPipeline_Docs). 답변과 진행 보고는 한국어로 한다.

- 전용 Read/Grep/Glob/Write가 없으면 범위를 좁힌 읽기 전용 검색·파일 조회와 패치 도구를 쓴다. Claude의 자동 승인이나 Bash 허용 목록을 Codex 권한으로 해석하지 않는다. `.claude/settings.json`의 금지 대상·엔진 읽기 전용 범위를 지키고 각 런타임의 승인 정책을 따른다.
- 관련 작업 전에 `.claude/skills/*/SKILL.md`의 name·description을 확인하고 맞는 본문만 읽어 실행한다. 네이티브 목록이 비거나 오래돼도 이 경로를 직접 사용한다. 연결·등록 및 전용 기능은 `Tools/agents/README.md` 참조. 보호된 탐색 경로·생성 TOML은 직접 편집하지 않는다. 공통 원본에서 수정하고 브리지로 확인한다.
- 이 PC의 기존 메모리 색인은 `~/.claude/projects/D--UE5Projects-AstralBreak/memory/MEMORY.md`다. 시작 시 접근 가능하면 관련 feedback(특히 workflow)과 필요한 영역 포인터만 읽는다. 없으면 저장소 문서와 현 브랜치 산출물을 대조한다. 자동 메모리에 쓰거나 비공개 기록을 가져오지 않는다.

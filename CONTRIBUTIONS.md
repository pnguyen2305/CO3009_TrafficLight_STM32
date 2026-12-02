# Team Contributions and Review Log

> **Governance Rule:** Every work package is committed by its author using their university Git identity on their personal branch (`Nguyen`, `Tung`, `Huy`), reviewed by a peer, and merged into `main` via merge commit (`--no-ff`) so individual authorship remains auditable.

## 1. Member Ownership Summary

| Member | Student ID | GitHub Branch | Owned Modules & Documentation | Agreed Share |
|---|---:|---|---|---:|
| **Nguyen Phuc Nguyen** | 2452859 | `Nguyen` | `.gitignore`, `PROJECT_PLAN.md`, `README.md`, `TrafficLight_XNUCLEO_F103RB.ioc`, `main.h/.c`, `global.h/.c`, `software_timer.h/.c`, `traffic_light.h/.c`, `fsm_automatic.h/.c`, Report Sections 1–2 | 33.3% |
| **Nguyen Viet Tung** | 2453391 | `Tung` | `CHECKPOINTS.md`, `CONTRIBUTIONS.md`, `Docs/fsm_specification.md`, `button.h/.c`, `lcd.h/.c`, `fsm_manual.h/.c`, Edge-Case Hardware QA, Report Sections 3–4 | 33.3% |
| **Nguyen Van Minh Huy** | 2452401 | `Huy` | `DECISIONS.md`, `scheduler.h/.c` (mandatory O(1) relative-delay queue), `dht20.h/.c` (split-phase I2C + CRC-8), `fsm_tuning.h/.c` (auto-balancing `R = G + Y`), Stability QA, Report Sections 5–6 | 33.3% |

## 2. Work Package Traceability Matrix

| Phase | Work Package | Author | Key Files | Reviewer | Status |
|---|---|---|---|---|---|
| **Phase 1** | Repo Setup, `.ioc` & Light Test | Nguyen | `.gitignore`, `PROJECT_PLAN.md`, `README.md`, `*.ioc`, `Core/Src/main.c` | Tung | Merged |
| **Phase 1** | Governance & Button HW Test | Tung | `CHECKPOINTS.md`, `CONTRIBUTIONS.md`, `Core/Src/main.c` | Huy | Merged |
| **Phase 1** | Decisions Log & I2C Bus Scan | Huy | `DECISIONS.md`, `Core/Src/main.c` | Nguyen | Merged |
| **Phase 2** | Mandatory O(1) Scheduler | Huy | `Core/Inc/scheduler.h`, `Core/Src/scheduler.c` | Nguyen | Merged |
| **Phase 2** | Global, Software Timer & Traffic Light | Nguyen | `global.h/.c`, `software_timer.h/.c`, `traffic_light.h/.c` | Huy | Merged |
| **Phase 2** | 10 ms Debounced Button Driver | Tung | `Core/Inc/button.h`, `Core/Src/button.c` | Huy | Merged |
| **Phase 3** | Automatic Traffic Light FSM | Nguyen | `Core/Inc/fsm_automatic.h`, `Core/Src/fsm_automatic.c` | Tung | Merged |
| **Phase 3** | DHT20 I2C Driver & Tuning FSM | Huy | `dht20.h/.c`, `fsm_tuning.h/.c` | Tung | Merged |
| **Phase 3** | Non-Blocking LCD Driver & Manual FSM | Tung | `lcd.h/.c`, `fsm_manual.h/.c`, `Docs/fsm_specification.md` | Huy | Merged |
| **Phase 4** | Hardware Fixes, Final Integration & README | Nguyen | `global.h/.c`, `traffic_light.h/.c`, `fsm_automatic.c`, `main.c`, `README.md` | Tung | Ready / Final |
| **Phase 4** | Final Manual/LCD Sync, FSM Docs & Trackers | Tung | `button.h/.c`, `lcd.h/.c`, `fsm_manual.h/.c`, `Docs/fsm_specification.md`, `CHECKPOINTS.md`, `CONTRIBUTIONS.md` | Huy | Ready / Final |
| **Phase 4** | Tuning Auto-Balance (`R = G + Y`) & Final QA | Huy | `fsm_tuning.h/.c`, `DECISIONS.md`, Final PDF Report | Nguyen | Ready / Final |

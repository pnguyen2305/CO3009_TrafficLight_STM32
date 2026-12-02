# Project Milestone Checkpoints

> **Audit Rule:** A checkpoint item is marked complete only after its corresponding Pull Request has been reviewed, verified on hardware or build check, and merged into `main`.

## 1. Phase Milestone Summary Table

| Milestone Tag | Phase Window | Status | Verification Summary |
|---|---|---|---|
| `m1-hardware` | Phase 1 (09 Nov – 12 Nov 2026) | Completed | Repo initialized, `.ioc` configured (`NUCLEO-F103RB`, `Serial Wire`, `TIM2` 10 ms @ 64 MHz, `I2C1` PB8/PB9), Steps 3.1–3.4 hardware verified |
| `m2-scheduler-hal` | Phase 2 (13 Nov – 16 Nov 2026) | Completed | O(1) `scheduler` + one-shot verified; `global`, `software_timer`, `traffic_light`, `button` modules completed |
| `m3-fsm` | Phase 3 (17 Nov – 20 Nov 2026) | Completed | `dht20` split-phase I2C driver & `lcd` differential I2C driver verified; `fsm_automatic`, `fsm_manual`, `fsm_tuning` integrated |
| `v1.0-final` | Phase 4 (Final Closeout) | Ready for Release | Hardware LED truth table fixed (`00=OFF, 01=YEL, 10=GRN, 11=RED`), `YELLOW` naming unified, buttons remapped (`D7–D10`), edge cases verified on XNUCLEO-F103RB |

## 2. Detailed Verification Checklist (Part B Guide Alignment)

### Step 1, Step 2 & Step 3 — Repo, `.ioc` & Hardware Verification
- [x] Single GitHub repository created with `.gitignore`, `README.md`, `PROJECT_PLAN.md`, `CHECKPOINTS.md`, `CONTRIBUTIONS.md`, and `DECISIONS.md`.
- [x] All 3 members (`Nguyen`, `Tung`, `Huy`) added as collaborators and committed using their university Git identity.
- [x] STM32CubeIDE project created via **Board Selector -> NUCLEO-F103RB** with **SYS -> Debug = Serial Wire** (`PA13/PA14`).
- [x] `TIM2` configured for `10 ms` periodic interrupt (`PSC = 6399, ARR = 99` at `f_TIM = 64 MHz`, `NVIC` enabled).
- [x] Pin mapping for `D3–D10` (`PB3, PB5, PB4, PB10, PA8, PA9, PC7, PB6`) and `I2C1` (`PB8, PB9`) configured in `.ioc`.
- [x] Verified 2-pin traffic light truth table on hardware: `(0,0)=OFF`, `(0,1)=YELLOW`, `(1,0)=GREEN`, `(1,1)=RED`.
- [x] Verified active-low logic (`GPIO_PIN_RESET` when pressed, `GPIO_PULLUP`) on `D7–D10` and `PC13`.
- [x] `I2C1` scan discovered both devices (`DHT20` at `0x38` and `LCD` auto-detected at `0x3E` / `0x20..0x3F`).

### Step 4 — Mandatory O(1) Scheduler
- [x] `SCH_Update()` runs in strict **O(1)** time by decrementing only `SCH_tasks_G[0].Delay`.
- [x] `SCH_Add_Task()` inserts tasks in sorted relative-delay order; `SCH_Delete_Task()` restores remaining delay to the next task.
- [x] One-shot tasks (`Period = 0`) execute once and self-delete (actively used by `dht20_fetch_result` at `100 ms`).
- [x] Zero `HAL_Delay()` calls inside the main loop or any scheduled task.

### Step 5 — Supporting Hardware Modules
- [x] `software_timer.h/.c` updates `MAX_TIMERS` channels every `10 ms` via a scheduler task.
- [x] `button.h/.c` debounces 4 external buttons every `10 ms` (3-register filter `KeyReg0..KeyReg3`) with consume-on-read `isButtonPressed(i)` and 1 s long-press auto-repeat (`250 ms`).
- [x] `traffic_light.h/.c` encapsulates 2-pin GPIO writes (`traffic_set`, `traffic_get`, `traffic_blink_color`, `traffic_blink_reset`).
- [x] `dht20.h/.c` reads temperature and humidity every `2 s` using non-blocking split-phase I2C + CRC-8 validation.
- [x] `lcd.h/.c` auto-detects Grove `0x3E` and PCF8574 `0x20..0x3F` displays and refreshes differentially every `20 ms` (max 10 I2C ops/run).
- [x] Zero `HAL_*` calls outside `main.c` and Step 5 supporting modules.

### Step 6 & Step 7 — State Machines, System Testing & Submission
- [x] Complete FSM specification and transition diagrams documented in `Docs/fsm_specification.md`.
- [x] Automatic mode cycles 4 phases (`RED1–GREEN2 -> RED1–YELLOW2 -> GREEN1–RED2 -> YELLOW1–RED2`) with 1 s countdowns.
- [x] Manual mode preserves active road on entry and switches via `D7` (`BTN_SET`) through a safety Yellow buffer equal to active `time_yellow`.
- [x] Tuning mode blinks both roads at `2 Hz`, auto-balances `R = G + Y` (`2 <= R <= 99, G >= 1, Y >= 1`), and commits immediately on `D7` (`BTN_SET`).
- [x] Edge cases verified: mode switch during Yellow, rapid button presses during Yellow clearance, min/max bounds (`R=2` & `R=99`), partial save + abort, DHT20 hot-unplug/replug, and continuous stability run.
- [ ] Final PDF report `CO3009_2452859_2453391_2452401_Report.pdf` exported with `v1.0-final` commit hash and uploaded to LMS.

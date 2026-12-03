# Finite State Machine (FSM) Specification & Diagrams

This document defines the complete state machine architecture for the **CO3009 Two-Road Traffic Light System** on the **XNUCLEO-F103RB** board. All three FSMs (`fsm_automatic.c`, `fsm_manual.c`, `fsm_tuning.c`) run as periodic `10 ms` tasks on the O(1) cooperative scheduler and contain **zero direct `HAL_*` calls**.

## 1. Button Mapping Summary

| Physical Grove Pin | STM32 Pin | Macro (`global.h`) | Automatic Mode | Manual Mode | Tuning Mode |
|---|---|---|---|---|---|
| `D7` | `PA8` | `BTN_SET` | Unused | Switch active road (through Yellow buffer) | Save (`time_* = draft_*`) & advance color |
| `D8` | `PA9` | `BTN_MODE` | Enter Manual (`MAN_INIT`) | Enter Tuning (`TUNE_INIT`) | Exit to Automatic (`AUTO_INIT`) |
| `D9` | `PC7` | `BTN_DEC` | Unused | Unused | Decrement `-1s` (hold > 1 s: repeat `250 ms`) |
| `D10` | `PB6` | `BTN_INC` | Unused | Unused | Increment `+1s` (hold > 1 s: repeat `250 ms`) |

## 2. Top-Level Mode Switching State Machine

Every mode transition clears all active software timers (`clearAllTimers()`), clears stale button flags (`clearAllButtonFlags()`), flags `lcd_needs_update = 1`, and enters the target mode through its dedicated `*_INIT` state.

```mermaid
stateDiagram-v2
    [*] --> AUTO_INIT : global_init()
    AUTO_INIT --> Automatic : Init timers & Road1=RED, Road2=GREEN
    Automatic --> MAN_INIT : BTN_MODE (D8)
    MAN_INIT --> Manual : Preserve current Green/Yellow phase
    Manual --> TUNE_INIT : BTN_MODE (D8)
    TUNE_INIT --> Tuning : Copy time_* to draft_*, blink 2 Hz
    Tuning --> AUTO_INIT : BTN_MODE (D8) OR BTN_SET (D7) in TUNE_GREEN
```

### Mode Transition Safety Guarantees (Assessment Criterion 2 — 30%)

1. **Mutual Exclusion Invariant:** In all operational traffic modes (`Automatic` and `Manual`) and during every mode transition, Road 1 and Road 2 are **never `GREEN` simultaneously**.
2. **`Automatic -> Manual` Safe Entry (`MAN_INIT`):** `fsm_manual_run()` queries `traffic_get(ROAD_1)` and `traffic_get(ROAD_2)`:
   - If Road 1 was `GREEN`, Manual enters `MAN_GREEN1_RED2` (no abrupt Green -> Red jump).
   - If either road was `YELLOW`, Manual enters `MAN_YELLOW1_RED2` or `MAN_RED1_YELLOW2` and completes a full `time_yellow` clearance phase before switching to Red.
   - Otherwise, Manual enters `MAN_RED1_GREEN2`.
3. **`Manual -> Tuning` Safe Entry (`TUNE_INIT`):** Active timers and button flags are cleared; `draft_red`, `draft_yellow`, and `draft_green` are copied from the active durations; both roads blink at `2 Hz` (`250 ms` half-period) in the color being edited.
4. **`Tuning -> Automatic` Safe Entry (`AUTO_INIT`):** Re-initializes countdowns (`road1_countdown = time_red`, `road2_countdown = time_green`) and timers cleanly using the latest committed durations.

## 3. Automatic Mode FSM (`fsm_automatic.c`)

```mermaid
stateDiagram-v2
    AUTO_INIT --> AUTO_RED1_GREEN2 : setTimer(TRAFFIC, time_green*1000)
    AUTO_RED1_GREEN2 --> AUTO_RED1_YELLOW2 : timer_flag[TRAFFIC] == 1
    AUTO_RED1_YELLOW2 --> AUTO_GREEN1_RED2 : timer_flag[TRAFFIC] == 1
    AUTO_GREEN1_RED2 --> AUTO_YELLOW1_RED2 : timer_flag[TRAFFIC] == 1
    AUTO_YELLOW1_RED2 --> AUTO_RED1_GREEN2 : timer_flag[TRAFFIC] == 1
```

| State | Road 1 (`D4–D3`) | Road 2 (`D6–D5`) | Duration | LCD Line 0 Format |
|---|---|---|---|---|
| `AUTO_RED1_GREEN2` | `RED` | `GREEN` | `time_green` | `AUTO R1:xx G2:xx` |
| `AUTO_RED1_YELLOW2` | `RED` | `YELLOW` | `time_yellow` | `AUTO R1:xx Y2:xx` |
| `AUTO_GREEN1_RED2` | `GREEN` | `RED` | `time_green` | `AUTO G1:xx R2:xx` |
| `AUTO_YELLOW1_RED2` | `YELLOW` | `RED` | `time_yellow` | `AUTO Y1:xx R2:xx` |

## 4. Manual Mode FSM (`fsm_manual.c`)

When the operator presses **`BTN_SET` (`D7`)** to switch the active green road, the FSM always inserts a mandatory **Yellow clearance state** lasting `time_yellow` seconds (ignoring any additional `BTN_SET` presses during Yellow).

```mermaid
stateDiagram-v2
    MAN_INIT --> MAN_RED1_GREEN2 : Default / Road2 Green
    MAN_INIT --> MAN_GREEN1_RED2 : Road1 Green
    MAN_INIT --> MAN_RED1_YELLOW2 : Road2 Yellow
    MAN_INIT --> MAN_YELLOW1_RED2 : Road1 Yellow

    MAN_RED1_GREEN2 --> MAN_RED1_YELLOW2 : BTN_SET (D7)
    MAN_RED1_YELLOW2 --> MAN_GREEN1_RED2 : timer_flag[TRAFFIC] == 1 (time_yellow)
    MAN_GREEN1_RED2 --> MAN_YELLOW1_RED2 : BTN_SET (D7)
    MAN_YELLOW1_RED2 --> MAN_RED1_GREEN2 : timer_flag[TRAFFIC] == 1 (time_yellow)
```

| State | Road 1 | Road 2 | LCD Line 0 | LCD Line 1 |
|---|---|---|---|---|
| `MAN_RED1_GREEN2` | `RED` | `GREEN` | `MAN 1:RED 2:GRN` | `T:xx.xC H:xx.x%` |
| `MAN_RED1_YELLOW2` | `RED` | `YELLOW` | `MAN 1:RED 2:YEL` | `Switching... xxs` |
| `MAN_GREEN1_RED2` | `GREEN` | `RED` | `MAN 1:GRN 2:RED` | `T:xx.xC H:xx.x%` |
| `MAN_YELLOW1_RED2` | `YELLOW` | `RED` | `MAN 1:YEL 2:RED` | `Switching... xxs` |

## 5. Timing Adjustment (Tuning) Mode FSM (`fsm_tuning.c`)

```mermaid
stateDiagram-v2
    TUNE_INIT --> TUNE_RED : Copy time_* to draft_*
    TUNE_RED --> TUNE_YELLOW : BTN_SET (D7) [commit & next]
    TUNE_YELLOW --> TUNE_GREEN : BTN_SET (D7) [commit & next]
    TUNE_GREEN --> AUTO_INIT : BTN_SET (D7) [commit & exit]
    TUNE_RED --> AUTO_INIT : BTN_MODE (D8) [discard current]
    TUNE_YELLOW --> AUTO_INIT : BTN_MODE (D8) [discard current]
    TUNE_GREEN --> AUTO_INIT : BTN_MODE (D8) [discard current]
```

### Auto-Balancing Duration Rules (`R = G + Y`, `2 <= R <= 99`, `G >= 1`, `Y >= 1`)

| State | Blinking Color (Both Roads, `2 Hz`) | `BTN_INC` (`D10`, `+1`) | `BTN_DEC` (`D9`, `-1`) | `BTN_SET` (`D7`) |
|---|---|---|---|---|
| `TUNE_RED` | `LIGHT_RED` | `R++`, `G++` (while `R < 99`) | If `G > 1`: `G--`, `R--`; else if `Y > 1`: `Y--`, `R--` (while `R > 2`) | Commit `time_*` -> `TUNE_YELLOW` |
| `TUNE_YELLOW` | `LIGHT_YELLOW` | `Y++`, `R++` (while `R < 99`) | `Y--`, `R--` (while `Y > 1`) | Commit `time_*` -> `TUNE_GREEN` |
| `TUNE_GREEN` | `LIGHT_GREEN` | `G++`, `R++` (while `R < 99`) | `G--`, `R--` (while `G > 1`) | Commit `time_*` -> `AUTO_INIT` |

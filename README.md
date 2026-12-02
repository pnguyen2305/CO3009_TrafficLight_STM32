# CO3009 Course Project — Two-Road Traffic Light System (XNUCLEO-F103RB)

Course Project (BTL) for **Microprocessors – Microcontrollers (CO3009)**, Semester 1, Academic Year 2026–2027, Faculty of Computer Science and Engineering — Ho Chi Minh City University of Technology (HCMUT - VNU-HCM).

## 1. Team Members

| Full Name | Student ID | GitHub Branch | Primary Responsibilities |
|---|---:|---|---|
| **Nguyen Phuc Nguyen** | 2452859 | `Nguyen` | `.ioc` Hardware Setup, `global`, `software_timer`, `traffic_light`, `fsm_automatic`, System Integration & `README.md` |
| **Nguyen Viet Tung** | 2453391 | `Tung` | `button` (10 ms Debounce & Long-Press), `lcd` (Non-Blocking I2C Display), `fsm_manual`, Mode Switching & Edge-Case QA |
| **Nguyen Van Minh Huy** | 2452401 | `Huy` | Mandatory O(1) `scheduler`, `dht20` (Split-Phase I2C Sensor), `fsm_tuning`, Stability QA & Complexity Analysis |

## 2. System Overview

This project implements a deterministic, non-blocking **Two-Road Intersection Traffic Light Controller** on the **XNUCLEO-F103RB** board (`STM32F103RB`) fitted with a Grove expansion shield:

- **O(1) Cooperative Scheduler (`scheduler.h/.c`):** All 9 periodic tasks and the dynamic DHT20 one-shot task execute via a relative-delay sorted static array ticked by `TIM2` (`10 ms`, `PSC = 6399`, `ARR = 99` at `64 MHz`). `SCH_Update()` runs in strict **O(1)** time. Zero `HAL_Delay()` calls are used inside the main loop or tasks.
- **Automatic Mode (`fsm_automatic.h/.c`):** Cycles Road 1 and Road 2 through 4 phases (`RED1–GREEN2`, `RED1–YELLOW2`, `GREEN1–RED2`, `YELLOW1–RED2`) with live 1-second countdowns on the LCD (default: `Red = 5s`, `Green = 3s`, `Yellow = 2s`).
- **Manual Mode (`fsm_manual.h/.c`):** Preserves the active road phase upon entry and switches right-of-way via `BTN_SET` (`D7`) through a mandatory safety Yellow buffer equal to the active `time_yellow` duration.
- **Timing Adjustment Mode (`fsm_tuning.h/.c`):** Blinks both traffic light modules at `2 Hz` (`250 ms`) in the color being edited (`TUNE_RED -> TUNE_YELLOW -> TUNE_GREEN`), auto-balances `Red = Green + Yellow` (`2 <= R <= 99`, `G >= 1`, `Y >= 1`) on every increment/decrement, and commits immediately upon pressing `BTN_SET` (`D7`).
- **Environment Telemetry & Non-Blocking LCD (`dht20.h/.c`, `lcd.h/.c`):** Reads temperature and humidity every `2 s` using a split-phase one-shot task (`100 ms`) with CRC-8 verification, and updates the 16x2 I2C LCD (`0x3E` or `PCF8574`) differentially every `20 ms` (max 10 I2C ops/run) without missing scheduler ticks.
- **On-Board Status LEDs (`main.c`):** `LED_PC9` toggles every `500 ms` (scheduler heartbeat); `LED_PA5` indicates the active mode (`OFF` = Automatic, `ON` = Manual, `250 ms blink` = Tuning).

## 3. Hardware Pin Mapping and Controls

| Device | Grove / Arduino Connector | STM32 Pin | Mode | `.ioc` User Label | Function |
|---|---|---|---|---|---|
| **Traffic Light 1 (Road 1)** | `D3`, `D4` | `PB3`, `PB5` | Output Push-Pull | `TL1_A`, `TL1_B` | 2-pin 4-state encoding |
| **Traffic Light 2 (Road 2)** | `D5`, `D6` | `PB4`, `PB10` | Output Push-Pull | `TL2_A`, `TL2_B` | 2-pin 4-state encoding |
| **Button 1 (`BTN_SET`)** | `D7` | `PA8` | Input Pull-Up | `BTN_1` | Manual road switch / Tuning OK (save & next) |
| **Button 2 (`BTN_MODE`)** | `D8` | `PA9` | Input Pull-Up | `BTN_2` | Cycle mode (`Auto -> Manual -> Tuning -> Auto`) |
| **Button 3 (`BTN_DEC`)** | `D9` | `PC7` | Input Pull-Up | `BTN_3` | Tuning `-1s` (hold > 1s: auto-repeat `250 ms`) |
| **Button 4 (`BTN_INC`)** | `D10` | `PB6` | Input Pull-Up | `BTN_4` | Tuning `+1s` (hold > 1s: auto-repeat `250 ms`) |
| **DHT20 & 16x2 I2C LCD** | Red I2C Slot | `PB8` (`SCL`), `PB9` (`SDA`) | `I2C1` (100 kHz) | `I2C1_SCL`, `I2C1_SDA` | Sensor (`0x38`) & LCD auto-detect |
| **On-Board LEDs / Button** | Built-in | `PA5`, `PC9` / `PC13` | Output / Input | `LED_PA5`, `LED_PC9`, `USER_BTN` | Mode LED, Heartbeat LED |

### Verified 2-Pin Traffic Light Truth Table (`traffic_light.c`)

| `TL_A` (`D3` / `D5`) | `TL_B` (`D4` / `D6`) | Traffic Light State |
|---|---|---|
| `0` | `0` | `LIGHT_OFF` |
| `0` | `1` | `LIGHT_YELLOW` |
| `1` | `0` | `LIGHT_GREEN` |
| `1` | `1` | `LIGHT_RED` |

## 4. Repository Structure

```text
CO3009_TrafficLight_STM32/
├── .gitignore
├── README.md
├── PROJECT_PLAN.md
├── CHECKPOINTS.md
├── CONTRIBUTIONS.md
├── DECISIONS.md
├── TrafficLight_XNUCLEO_F103RB.ioc
├── Report/
│   └── CO3009_2452859_2453391_2452401_Report.pdf
└── Core/
    ├── Inc/   (main.h, global.h, scheduler.h, software_timer.h, button.h, traffic_light.h, dht20.h, lcd.h, fsm_automatic.h, fsm_manual.h, fsm_tuning.h)
    └── Src/   (main.c, global.c, scheduler.c, software_timer.c, button.c, traffic_light.c, dht20.c, lcd.c, fsm_automatic.c, fsm_manual.c, fsm_tuning.c)
```

## 5. Build, Flashing, and Operation Instructions

1. Open **STM32CubeIDE** -> **File -> Open Projects from File System...** -> select the repository root folder.
2. Confirm in `TrafficLight_XNUCLEO_F103RB.ioc` that **System Core -> SYS -> Debug** is set to **Serial Wire**.
3. Build via **Project -> Build Project** (`Ctrl + B`) and verify `0 errors`.
4. Connect the **XNUCLEO-F103RB** board via Mini-USB (ST-LINK) and flash via **Run -> Run** (`F11`).
5. **Operation:**
   - The system boots into **Automatic Mode**, cycling both roads and displaying live countdowns plus DHT20 temperature/humidity on the LCD.
   - Press **`D8` (`BTN_MODE`)** to switch to **Manual Mode**; press **`D7` (`BTN_SET`)** to switch the active green road safely through the Yellow clearance phase.
   - Press **`D8` (`BTN_MODE`)** again to enter **Tuning Mode** (`SET RED -> SET YELLOW -> SET GREEN`); adjust durations with **`D10` (`+`)** and **`D9` (`-`)** (auto-keeping `R = G + Y`), press **`D7` (`OK`)** to save and advance, or press **`D8` (`MODE`)** to return immediately to Automatic Mode.

#include "fsm_tuning.h"

/*
 * Timing Adjustment (Tuning) mode
 * --------------------------------
 *   TUNE_INIT -> TUNE_RED --SET--> TUNE_YELLOW --SET--> TUNE_GREEN --SET--> AUTO_INIT
 *   - Pressing BTN_SET (D7) immediately commits (time_red, time_yellow, time_green)
 *     and advances to the next color (or exits to AUTO_INIT after TUNE_GREEN).
 *   - Pressing BTN_MODE (D8) exits immediately to AUTO_INIT: any color already
 *     confirmed with BTN_SET is preserved; unsaved edits on the current screen
 *     are discarded.
 *
 * Auto-balancing rules (always maintains R = G + Y, 2 <= R <= 99, G >= 1, Y >= 1):
 *   - TUNE_RED:
 *       BTN_INC (+1): R++, G++   (while R < 99)
 *       BTN_DEC (-1): if G > 1 -> G--, R--; else if Y > 1 -> Y--, R-- (while R > 2)
 *   - TUNE_YELLOW:
 *       BTN_INC (+1): Y++, R++   (while R < 99)
 *       BTN_DEC (-1): Y--, R--   (while Y > 1)
 *   - TUNE_GREEN:
 *       BTN_INC (+1): G++, R++   (while R < 99)
 *       BTN_DEC (-1): G--, R--   (while G > 1)
 *
 * Both traffic light modules blink at 2 Hz in the color being edited.
 * Zero HAL_* calls in this file.
 */

static void tune_exit_to_auto(void) {
    clearAllTimers();
    clearAllButtonFlags();
    lcd_needs_update = 1;
    status = AUTO_INIT;
}

static void tune_enter(SystemState_t next) {
    traffic_set(ROAD_1, LIGHT_OFF);
    traffic_set(ROAD_2, LIGHT_OFF);
    traffic_blink_reset();
    setTimer(TIMER_BLINK_2HZ, TUNE_BLINK_HALF_MS);
    lcd_needs_update = 1;
    status = next;
}

static void tune_enter_error(void) {
    traffic_set(ROAD_1, LIGHT_OFF);
    traffic_set(ROAD_2, LIGHT_OFF);
    clearTimer(TIMER_BLINK_2HZ);
    setTimer(TIMER_TRAFFIC, TUNE_ERROR_SHOW_MS);
    lcd_needs_update = 1;
    status = TUNE_ERROR;
}

static void tune_blink(TrafficColor_t color) {
    if (timer_flag[TIMER_BLINK_2HZ] == 1) {
        setTimer(TIMER_BLINK_2HZ, TUNE_BLINK_HALF_MS);
        traffic_blink_color(color);
    }
}

static void tune_adjust_red(void) {
    uint8_t inc = isButtonPressed(BTN_INC) | isButtonLongPressed(BTN_INC);
    uint8_t dec = isButtonPressed(BTN_DEC) | isButtonLongPressed(BTN_DEC);

    if (inc && (draft_red < TUNE_MAX_RED_SECONDS)) {
        draft_red++;
        draft_green++;
        lcd_needs_update = 1;
    }
    if (dec && (draft_red > TUNE_MIN_RED_SECONDS)) {
        if (draft_green > TUNE_MIN_SECONDS) {
            draft_green--;
            draft_red--;
            lcd_needs_update = 1;
        } else if (draft_yellow > TUNE_MIN_SECONDS) {
            draft_yellow--;
            draft_red--;
            lcd_needs_update = 1;
        }
    }
}

static void tune_adjust_yellow(void) {
    uint8_t inc = isButtonPressed(BTN_INC) | isButtonLongPressed(BTN_INC);
    uint8_t dec = isButtonPressed(BTN_DEC) | isButtonLongPressed(BTN_DEC);

    if (inc && (draft_red < TUNE_MAX_RED_SECONDS)) {
        draft_yellow++;
        draft_red++;
        lcd_needs_update = 1;
    }
    if (dec && (draft_yellow > TUNE_MIN_SECONDS)) {
        draft_yellow--;
        draft_red--;
        lcd_needs_update = 1;
    }
}

static void tune_adjust_green(void) {
    uint8_t inc = isButtonPressed(BTN_INC) | isButtonLongPressed(BTN_INC);
    uint8_t dec = isButtonPressed(BTN_DEC) | isButtonLongPressed(BTN_DEC);

    if (inc && (draft_red < TUNE_MAX_RED_SECONDS)) {
        draft_green++;
        draft_red++;
        lcd_needs_update = 1;
    }
    if (dec && (draft_green > TUNE_MIN_SECONDS)) {
        draft_green--;
        draft_red--;
        lcd_needs_update = 1;
    }
}

static uint8_t tune_is_valid(void) {
    return ((draft_red == draft_green + draft_yellow) &&
            (draft_red >= TUNE_MIN_RED_SECONDS) &&
            (draft_red <= TUNE_MAX_RED_SECONDS) &&
            (draft_green >= TUNE_MIN_SECONDS) &&
            (draft_yellow >= TUNE_MIN_SECONDS)) ? 1U : 0U;
}

static uint8_t tune_commit(void) {
    if (tune_is_valid()) {
        time_red    = draft_red;
        time_yellow = draft_yellow;
        time_green  = draft_green;
        return 1U;
    }
    return 0U;
}

void fsm_tuning_run(void) {
    switch (status) {
        case TUNE_INIT:
            clearAllTimers();
            clearAllButtonFlags();
            draft_red    = time_red;
            draft_yellow = time_yellow;
            draft_green  = time_green;
            tune_enter(TUNE_RED);
            break;

        case TUNE_RED:
            if (isButtonPressed(BTN_MODE)) {
                tune_exit_to_auto();
                break;
            }
            if (isButtonPressed(BTN_SET)) {
                if (tune_commit()) {
                    tune_enter(TUNE_YELLOW);
                } else {
                    tune_enter_error();
                }
                break;
            }
            tune_adjust_red();
            tune_blink(LIGHT_RED);
            break;

        case TUNE_YELLOW:
            if (isButtonPressed(BTN_MODE)) {
                tune_exit_to_auto();
                break;
            }
            if (isButtonPressed(BTN_SET)) {
                if (tune_commit()) {
                    tune_enter(TUNE_GREEN);
                } else {
                    tune_enter_error();
                }
                break;
            }
            tune_adjust_yellow();
            tune_blink(LIGHT_YELLOW);
            break;

        case TUNE_GREEN:
            if (isButtonPressed(BTN_MODE)) {
                tune_exit_to_auto();
                break;
            }
            if (isButtonPressed(BTN_SET)) {
                if (tune_commit()) {
                    tune_exit_to_auto();
                } else {
                    tune_enter_error();
                }
                break;
            }
            tune_adjust_green();
            tune_blink(LIGHT_GREEN);
            break;

        case TUNE_ERROR:
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                tune_exit_to_auto();
            }
            break;

        default:
            break;
    }
}
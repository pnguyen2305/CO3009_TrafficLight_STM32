#include "fsm_manual.h"

/* Helper: return current active yellow duration (fallback to 2s if invalid) */
static int get_manual_yellow_duration(void) {
    return (time_yellow >= 1) ? time_yellow : 2;
}

/* Helper: switch to Tuning mode safely */
static void transition_to_tuning(void) {
    clearAllTimers();
    clearAllButtonFlags();
    lcd_needs_update = 1U;
    status = TUNE_INIT;
}

/* Helper: 1-second yellow countdown */
static void update_manual_yellow_countdown(int *countdown_ptr) {
    if (timer_flag[TIMER_1S_TICK] == 1U) {
        setTimer(TIMER_1S_TICK, 1000U);
        if (*countdown_ptr > 1) {
            (*countdown_ptr)--;
        }
        lcd_needs_update = 1U;
    }
}

void fsm_manual_run(void) {
    int yel_sec = get_manual_yellow_duration();

    switch (status) {
        case MAN_INIT:
            /* Safe entry: preserve the road currently holding Green, or finish
             * a Yellow transition using the active time_yellow duration. */
            clearAllTimers();
            clearAllButtonFlags();
            road1_countdown = 0;
            road2_countdown = 0;

            if (traffic_get(ROAD_1) == LIGHT_GREEN) {
                traffic_set(ROAD_1, LIGHT_GREEN);
                traffic_set(ROAD_2, LIGHT_RED);
                status = MAN_GREEN1_RED2;
            } else if (traffic_get(ROAD_1) == LIGHT_YELLOW) {
                road1_countdown = yel_sec;
                road2_countdown = yel_sec;
                traffic_set(ROAD_1, LIGHT_YELLOW);
                traffic_set(ROAD_2, LIGHT_RED);
                setTimer(TIMER_TRAFFIC, (uint32_t)yel_sec * 1000U);
                setTimer(TIMER_1S_TICK, 1000U);
                status = MAN_YELLOW1_RED2;
            } else if (traffic_get(ROAD_2) == LIGHT_YELLOW) {
                road1_countdown = yel_sec;
                road2_countdown = yel_sec;
                traffic_set(ROAD_1, LIGHT_RED);
                traffic_set(ROAD_2, LIGHT_YELLOW);
                setTimer(TIMER_TRAFFIC, (uint32_t)yel_sec * 1000U);
                setTimer(TIMER_1S_TICK, 1000U);
                status = MAN_RED1_YELLOW2;
            } else {
                traffic_set(ROAD_1, LIGHT_RED);
                traffic_set(ROAD_2, LIGHT_GREEN);
                status = MAN_RED1_GREEN2;
            }

            lcd_needs_update = 1U;
            break;

        case MAN_RED1_GREEN2:
            traffic_set(ROAD_1, LIGHT_RED);
            traffic_set(ROAD_2, LIGHT_GREEN);

            if (isButtonPressed(BTN_SET)) {
                road1_countdown = yel_sec;
                road2_countdown = yel_sec;
                traffic_set(ROAD_1, LIGHT_RED);
                traffic_set(ROAD_2, LIGHT_YELLOW);
                setTimer(TIMER_TRAFFIC, (uint32_t)yel_sec * 1000U);
                setTimer(TIMER_1S_TICK, 1000U);
                lcd_needs_update = 1U;
                status = MAN_RED1_YELLOW2;
            } else if (isButtonPressed(BTN_MODE)) {
                transition_to_tuning();
            }
            break;

        case MAN_RED1_YELLOW2:
            traffic_set(ROAD_1, LIGHT_RED);
            traffic_set(ROAD_2, LIGHT_YELLOW);
            update_manual_yellow_countdown(&road2_countdown);

            /* Ignore BTN_SET during Yellow transition buffer */
            (void)isButtonPressed(BTN_SET);

            if (timer_flag[TIMER_TRAFFIC] == 1U) {
                clearTimer(TIMER_TRAFFIC);
                clearTimer(TIMER_1S_TICK);
                road1_countdown = 0;
                road2_countdown = 0;
                traffic_set(ROAD_1, LIGHT_GREEN);
                traffic_set(ROAD_2, LIGHT_RED);
                lcd_needs_update = 1U;
                status = MAN_GREEN1_RED2;
            } else if (isButtonPressed(BTN_MODE)) {
                transition_to_tuning();
            }
            break;

        case MAN_GREEN1_RED2:
            traffic_set(ROAD_1, LIGHT_GREEN);
            traffic_set(ROAD_2, LIGHT_RED);

            if (isButtonPressed(BTN_SET)) {
                road1_countdown = yel_sec;
                road2_countdown = yel_sec;
                traffic_set(ROAD_1, LIGHT_YELLOW);
                traffic_set(ROAD_2, LIGHT_RED);
                setTimer(TIMER_TRAFFIC, (uint32_t)yel_sec * 1000U);
                setTimer(TIMER_1S_TICK, 1000U);
                lcd_needs_update = 1U;
                status = MAN_YELLOW1_RED2;
            } else if (isButtonPressed(BTN_MODE)) {
                transition_to_tuning();
            }
            break;

        case MAN_YELLOW1_RED2:
            traffic_set(ROAD_1, LIGHT_YELLOW);
            traffic_set(ROAD_2, LIGHT_RED);
            update_manual_yellow_countdown(&road1_countdown);

            /* Ignore BTN_SET during Yellow transition buffer */
            (void)isButtonPressed(BTN_SET);

            if (timer_flag[TIMER_TRAFFIC] == 1U) {
                clearTimer(TIMER_TRAFFIC);
                clearTimer(TIMER_1S_TICK);
                road1_countdown = 0;
                road2_countdown = 0;
                traffic_set(ROAD_1, LIGHT_RED);
                traffic_set(ROAD_2, LIGHT_GREEN);
                lcd_needs_update = 1U;
                status = MAN_RED1_GREEN2;
            } else if (isButtonPressed(BTN_MODE)) {
                transition_to_tuning();
            }
            break;

        default:
            break;
    }
}
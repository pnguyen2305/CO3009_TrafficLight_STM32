#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "button.h"

/* Duration limits (seconds) maintaining R = G + Y at all times */
#define TUNE_MIN_SECONDS        1
#define TUNE_MIN_RED_SECONDS    2       /* Min R = min G (1) + min Y (1) */
#define TUNE_MAX_RED_SECONDS    99
#define TUNE_MAX_YELLOW_SECONDS 98
#define TUNE_MAX_GREEN_SECONDS  98

#define TUNE_BLINK_HALF_MS      250U    /* Toggle every 250 ms -> 2 Hz blink */
#define TUNE_ERROR_SHOW_MS      1000U   /* Fallback error display duration */

/* Timing adjustment state machine runner.
 * Scheduled every 1 tick (10 ms). Only acts when status is TUNE_*. */
void fsm_tuning_run(void);

#endif /* INC_FSM_TUNING_H_ */
#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "global.h"

/* Button electrical level (hardware test HW-03).
 * 1 = button pulls the pin to GND when pressed (pressed = 0); MCU pull-up on.
 * 0 = button drives the pin to VCC when pressed (pressed = 1); MCU pull-down on.
 * Only this line needs to change if the board reads the opposite level;
 * MX_GPIO_Init() in main.c uses BUTTON_GPIO_PULL. */
#define BUTTON_ACTIVE_LOW       1

#if BUTTON_ACTIVE_LOW
#define BUTTON_IS_PRESSED       GPIO_PIN_RESET
#define BUTTON_IS_RELEASED      GPIO_PIN_SET
#define BUTTON_GPIO_PULL        GPIO_PULLUP
#else
#define BUTTON_IS_PRESSED       GPIO_PIN_SET
#define BUTTON_IS_RELEASED      GPIO_PIN_RESET
#define BUTTON_GPIO_PULL        GPIO_PULLDOWN
#endif

#define DURATION_FOR_LONG_PRESS 100U    /* 100 ticks = 1 s before auto-repeat */
#define DURATION_FOR_AUTO_REPEAT 25U    /* 25 ticks = 250 ms between repeats  */

void button_init(void);
void button_reading(void);
uint8_t isButtonPressed(uint8_t index);
uint8_t isButtonLongPressed(uint8_t index);
void clearAllButtonFlags(void);

#endif /* INC_BUTTON_H_ */

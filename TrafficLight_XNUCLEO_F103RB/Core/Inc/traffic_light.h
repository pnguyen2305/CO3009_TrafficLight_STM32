#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "global.h"

void traffic_init(void);
void traffic_set(uint8_t road, TrafficColor_t color);
TrafficColor_t traffic_get(uint8_t road);          /* Last color written to a road */
void traffic_blink_color(TrafficColor_t color);    /* Both Road 1 & Road 2 blink color at 2 Hz */
void traffic_blink_reset(void);                    /* Next blink toggle turns the color ON */

#endif /* INC_TRAFFIC_LIGHT_H_ */
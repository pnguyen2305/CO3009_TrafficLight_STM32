#include "traffic_light.h"

/*
 * Traffic light module (hardware layer)
 * -------------------------------------
 * Hardware pin mapping in main.h:
 *   Road 1: TL1_A = PB3 (D3), TL1_B = PB5 (D4)
 *   Road 2: TL2_A = PB4 (D5), TL2_B = PB10 (D6)
 *
 * Verified physical LED truth table (D4/D6 = MSB, D3/D5 = LSB -> TL_B, TL_A):
 *   (TL_B, TL_A) = (0, 0) -> LIGHT_OFF
 *   (TL_B, TL_A) = (1, 0) -> LIGHT_YELLOW  (TL_A = 0, TL_B = 1)
 *   (TL_B, TL_A) = (0, 1) -> LIGHT_GREEN   (TL_A = 1, TL_B = 0)
 *   (TL_B, TL_A) = (1, 1) -> LIGHT_RED     (TL_A = 1, TL_B = 1)
 */
static const uint8_t COLOR_PIN_A[4] = {
    0U,     /* LIGHT_OFF    */
    1U,     /* LIGHT_RED    */
    0U,     /* LIGHT_YELLOW */
    1U      /* LIGHT_GREEN  */
};
static const uint8_t COLOR_PIN_B[4] = {
    0U,     /* LIGHT_OFF    */
    1U,     /* LIGHT_RED    */
    1U,     /* LIGHT_YELLOW */
    0U      /* LIGHT_GREEN  */
};

static TrafficColor_t current_color[2] = { LIGHT_OFF, LIGHT_OFF };
static uint8_t blink_on = 0U;

static void traffic_write_pins(GPIO_TypeDef *portA, uint16_t pinA,
                               GPIO_TypeDef *portB, uint16_t pinB,
                               TrafficColor_t color) {
    uint8_t idx = ((uint8_t)color <= (uint8_t)LIGHT_GREEN) ? (uint8_t)color : 0U;

    HAL_GPIO_WritePin(portA, pinA, COLOR_PIN_A[idx] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(portB, pinB, COLOR_PIN_B[idx] ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void traffic_init(void) {
    traffic_set(ROAD_1, LIGHT_OFF);
    traffic_set(ROAD_2, LIGHT_OFF);
    blink_on = 0U;
}

void traffic_set(uint8_t road, TrafficColor_t color) {
    if (road == ROAD_1) {
        traffic_write_pins(TL1_A_GPIO_Port, TL1_A_Pin,
                           TL1_B_GPIO_Port, TL1_B_Pin, color);
        current_color[0] = color;
    } else if (road == ROAD_2) {
        traffic_write_pins(TL2_A_GPIO_Port, TL2_A_Pin,
                           TL2_B_GPIO_Port, TL2_B_Pin, color);
        current_color[1] = color;
    }
}

TrafficColor_t traffic_get(uint8_t road) {
    if (road == ROAD_1) return current_color[0];
    if (road == ROAD_2) return current_color[1];
    return LIGHT_OFF;
}

void traffic_blink_reset(void) {
    blink_on = 0U;
}

/* Tuning-mode blink, called every 250 ms (2 Hz).
 * Both Road 1 (D4-D3) and Road 2 (D6-D5) blink the color being edited. */
void traffic_blink_color(TrafficColor_t color) {
    blink_on = (uint8_t)!blink_on;

    traffic_set(ROAD_1, blink_on ? color : LIGHT_OFF);
    traffic_set(ROAD_2, blink_on ? color : LIGHT_OFF);
}
#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "global.h"

/* I2C addresses (7-bit, shifted left by 1 for HAL).
 * lcd_init() probes them in this order and keeps the first that answers:
 *   0x3E          Grove 16x2 LCD (JHD1802 / JHD1313 text controller)
 *   0x27, 0x3F    PCF8574 / PCF8574A backpack, factory default
 *   0x20..0x26    PCF8574 with A0..A2 jumpers (HCMUT kits often use 0x21)
 *   0x39..0x3D    PCF8574A with jumpers (0x38 is skipped: that is the DHT20)
 */
#define LCD_ADDR_GROVE_NATIVE   (0x3EU << 1)
#define LCD_ADDR_PCF8574_1      (0x27U << 1)
#define LCD_ADDR_PCF8574_2      (0x3FU << 1)
#define LCD_ADDR_RGB_V4         (0x62U << 1)   /* Grove RGB backlight (PCA9632) */
#define LCD_ADDR_RGB_V5         (0x30U << 1)   /* Grove RGB backlight v5 */

#define LCD_COLS                16U
#define LCD_ROWS                2U

/* Budget of I2C operations (1 char or 1 cursor move) per lcd_refresh_task
 * call. One PCF8574 operation is ~0.45 ms at 100 kHz, so 10 operations stay
 * well below the 10 ms scheduler tick and never make the scheduler lose a
 * tick. A full 32-char redraw is spread over a few calls (~60-80 ms). */
#define LCD_OPS_PER_RUN         10U

/* Composed screen is rebuilt at least every LCD_COMPOSE_EVERY calls even
 * when nobody sets lcd_needs_update (periodic refresh). */
#define LCD_COMPOSE_EVERY       10U

/* 7-bit address of the detected LCD (0 = none). Visible in Live Expressions. */
extern uint8_t lcd_detected_addr7;

/* Public LCD driver API */
void lcd_init(I2C_HandleTypeDef *hi2c);
void lcd_clear(void);
void lcd_goto_xy(uint8_t row, uint8_t col);
void lcd_send_string(const char *str);
void lcd_send_num(int num);
uint8_t lcd_is_present(void);

/* Scheduler task, period 2 ticks (20 ms). Builds the screen for the current
 * mode and writes only the characters that changed, a few per call. */
void lcd_refresh_task(void);

#endif /* INC_LCD_H_ */

#ifndef LCD_H
#define LCD_H
#include "stm32f1xx_hal.h"

#define LCD_ADDR 0x4E

void lcd_init(I2C_HandleTypeDef *hi2c);
void lcd_send_cmd(char cmd);
void lcd_send_data(char data);
void lcd_send_string(char *str);
void lcd_goto_xy(int row, int col);
void lcd_clear(void);
void lcd_display_slots(uint8_t *slots, uint8_t empty_count);
void lcd_display_full(void);
#endif


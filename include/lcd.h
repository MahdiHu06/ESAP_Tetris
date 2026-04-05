#ifndef LCD_H
#define LCD_H

#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/spi.h"

void init_lcd_pins();
void lcd_reset();
void lcd_init();
void lcd_fill(uint16_t color);
void spi_send_data(uint8_t data);

#endif
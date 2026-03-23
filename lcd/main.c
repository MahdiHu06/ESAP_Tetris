#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "lcd.h"
#include "pin_config.h"

void lcd_reset_cb(int state) {
    gpio_put(PIN_RST, state);
}

void lcd_select_cb(int state) {
    gpio_put(PIN_CS, state);
}

void lcd_reg_select_cb(int state) {
    gpio_put(PIN_DC, state);
}


int main() {
    
    //initialise
    LCD_Init(lcd_reset_cb, lcd_select_cb, lcd_reg_select_cb);

    //clear
    LCD_Clear(BLACK);

    while (true) {
        
        LCD_Clear(RED);
        sleep_ms(1000); 
        LCD_Clear(BLUE);
        sleep_ms(1000); 
    }

    return 0;
}
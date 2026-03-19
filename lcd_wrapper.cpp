#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "lcd_wrapper.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);

void lcd_init() {
    lcd.init();
    lcd.backlight();
}

void lcd_clear() {
    lcd.clear();
}

void lcd_set_cursor(int row, int col) {
    lcd.setCursor(col, row); 
}

void lcd_print(char* text) {
    lcd.print(text);
}

void lcd_print_at(int row, int col, char* text) {
    lcd_set_cursor(row, col);
    lcd_print(text);
}


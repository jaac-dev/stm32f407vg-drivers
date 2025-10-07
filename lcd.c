#include "lcd.h"
#include "delay.h"
#include "gpio.h"

#include <stdlib.h>
#include <string.h>

void lcd_init() {
	// Initialize by instruction to get into 4-bit mode.
	lcd_write_nibble(0b0011, false);
	
	delay_ms(20);
	
	lcd_write_nibble(0b0011, false);
	
	delay_ms(20);
	
	lcd_write_nibble(0b0011, false);	
	
	delay_ms(20);
	
	lcd_write_nibble(0b0010, false);
	
	// Set the display mode.
	lcd_command_function_set(0, 1, 0);
	
	delay_ms(20);
	
	// Turn the display off.
	lcd_command_display_control(0, 0, 0);
	
	delay_ms(20);
	
	// Clear the display.
	lcd_command_clear();
	
	delay_ms(20);
	
	// Set entry mode.
	lcd_command_entry_mode_set(1, 0);
	
	delay_ms(20);
	
	// Set display on.
	lcd_command_display_control(1, 1, 1);
	
	delay_ms(20);
}

void lcd_write_nibble(uint8_t nibble, bool rs) {
	gpio_write(GPIOC, LCD_RS, rs ? 1 : 0);
	
	gpio_write(GPIOC, LCD_D7, (nibble & 8) != 0);
	gpio_write(GPIOC, LCD_D6, (nibble & 4) != 0);
	gpio_write(GPIOC, LCD_D5, (nibble & 2) != 0);
	gpio_write(GPIOC, LCD_D4, (nibble & 1) != 0);
	
	delay_ms(1); // Wait 1us.
	
	gpio_write(GPIOC, LCD_EN, 1);
	
	delay_ms(1); // Wait 1us.
	
	gpio_write(GPIOC, LCD_EN, 0);
	
	delay_ms(1); // Wait 1us.
}

void lcd_write(uint8_t data, bool rs) {
	lcd_write_nibble(data >> 4, rs);
	
	delay_ms(10);
	
	lcd_write_nibble(data & 0b1111, rs);
	
	delay_ms(10);
}

void lcd_command_clear() {
	lcd_write(0b00000001, false);
}

void lcd_command_return_home() {
	lcd_write(0b00000010, false);
}

void lcd_command_entry_mode_set(bool id, bool s) {
	uint8_t command = 0b00000100;
	
	if (id)
		command |= 2;
	if (s)
		command |= 1;
	
	lcd_write(command, false);
}

void lcd_command_display_control(bool d, bool c, bool b) {
	uint8_t command = 0b00001000;
	
	if (d)
		command |= 4;
	if (c)
		command |= 2;
	if (b)
		command |= 1;
	
	lcd_write(command, false);
}

void lcd_command_shift(bool sc, bool rl) {
	uint8_t command = 0b00010000;
	
	if (sc)
		command |= 8;
	if (rl)
		command |= 4;
	
	lcd_write(command, false);
}

void lcd_command_function_set(bool dl, bool n, bool f) {
	uint8_t command = 0b00100000;
	
	if (dl)
		command |= 16;
	if (n)
		command |= 8;
	if (f)
		command |= 4;
	
	lcd_write(command, false);
}

void lcd_command_ddram_address(uint8_t addr) {
	uint8_t command = 0b10000000 | (addr & 0b01111111);
	lcd_write(command, false);
}

void lcd_print(const char *data) {
	size_t len = strlen(data);
	
	for (size_t i = 0; i < len; i++)
		lcd_print_char(data[i]);
}

void lcd_print_char(char data) {
	lcd_write(data, true);
	delay_ms(2);
}

void lcd_set_pos(uint8_t col, bool row) {
	lcd_command_ddram_address(row ? col + 40 : col);
}
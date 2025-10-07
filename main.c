#include "lcd.h"
#include "delay.h"
#include "gpio.h"

#include <stdbool.h>
#include <string.h>

#include <stm32f407xx.h>

/// Enables the peripheral clocks.
void enable_clocks();

//=======================================//
//               UTILITIES               //
//=======================================//

/// Reverses the given string.
/// @arg str The string to reverse.
void str_reverse(char *str);

/// Transforms the given string to uppercase.
/// @arg str The string to capitalize.
void str_upper(char *str);

/// Checks if the given character is a vowel.
/// @arg ch The character to check.
/// @return Whether or not the character is a vowel.
bool str_is_vowel(char ch);

int main() {
	enable_clocks();

	gpio_configure_out(GPIOC, 6);
	gpio_configure_out(GPIOC, 7);
	gpio_configure_out(GPIOC, 8);
	gpio_configure_out(GPIOC, 9);
	gpio_configure_out(GPIOC, 10);
	gpio_configure_out(GPIOC, 11);
	
	delay_ms(20); // Wait 20ms.
	
	lcd_init();
	
	char message[] = "Hello, world!";
	lcd_print(message);
	
	delay_ms(1000);
	
	lcd_command_clear();
	str_reverse(message);
	lcd_print(message);
	
	delay_ms(1000);
	
	str_reverse(message);
	lcd_command_clear();
	
	for (size_t i = 0; i < strlen(message); i++) {
		lcd_print_char(message[i]);
		delay_ms(500);
	}
	
	delay_ms(1000);
	for (size_t i = 0; i < strlen(message); i++)
		if (str_is_vowel(message[i]))
			message[i] &= ~0x20;
		
	lcd_command_clear();
	lcd_print(message);
		
	while (1) {}
}

void enable_clocks() {
	// Enable GPIO C.
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
	
	// Enable TIM6.
	RCC->APB1ENR |= RCC_APB1ENR_TIM6EN;
}

void str_reverse(char *str) {
	char *right = str + strlen(str) - 1;
	char temp;
	while (right > str) {
		temp = *right;
		*right = *str;
		*str = temp;
		str++;
		right--;
	}
}

void str_upper(char *str) {
  while (*str != '\0') {
		if (*str >= 97 && *str <= 122)
			*str &= ~(0b00100000);
    str++;
  }
}

bool str_is_vowel(char ch) {
	switch (ch | 0x20) {
		case 'a':
		case 'e':
	  case 'i':
	  case 'o':
		case 'u':
			return true;
		default:
			return false;
	}
}
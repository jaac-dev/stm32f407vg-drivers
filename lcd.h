#pragma once

#include <stdbool.h>
#include <stdint.h>

#define LCD_RS 6
#define LCD_EN 7
#define LCD_D4 8
#define LCD_D5 9
#define LCD_D6 10
#define LCD_D7 11

//=======================================//
//            LCD: RAW ACCESS            //
//=======================================//

/// Initializes the LCD.
void lcd_init();

/// Writes a nibble to the LCD.
void lcd_write_nibble(uint8_t nibble, bool rs);

/// Writes a byte to the LCD.
void lcd_write(uint8_t data, bool rs);


//=======================================//
//             LCD: COMMANDS             //
//=======================================//

/// Issues the clear display command.
void lcd_command_clear();

/// Issues the return home command.
void lcd_command_return_home();

/// Issues the entry mode set command.
/// @arg id
/// @arg s
void lcd_command_entry_mode_set(bool id, bool s);

/// Issues the display control command.
/// @arg d
/// @arg c
/// @arg b
void lcd_command_display_control(bool d, bool c, bool b);

/// Issues the display/cursor shift command.
/// @arg sc
/// @arg rl
void lcd_command_shift(bool sc, bool rl);

/// Issues the function set command.
/// @arg dl
/// @arg n
/// @arg f
void lcd_command_function_set(bool dl, bool n, bool f);

/// Issues the DDRAM address command.
/// @arg addr
void lcd_command_ddram_address(uint8_t addr);


//=======================================//
//             LCD: FRONTEND             //
//=======================================//

/// Prints a message to the LCD.
/// @arg data The string to print.
void lcd_print(const char *data);

/// Prints a single character to the LCD.
/// @arg data The character to print.
void lcd_print_char(char data);

/// Sets the position of the cursor on the LCD.
/// @arg col The column.
/// @arg row Whether or not to be on the second row.
void lcd_set_pos(uint8_t col, bool row);
#ifndef LCD_H_
#define LCD_H_

#include "../../Common/std_types.h"

#define LCD_CLEAR_COMMAND 0x01
#define LCD_TWO_LINES_EIGHT_BITS_MODE 0x38
#define LCD_CURSOR_OFF 0x0C
#define LCD_SET_CURSOR_LOCATION 0x80

void LCD_init(void);
void LCD_sendCommand(uint8 command);
void LCD_displayCharacter(uint8 data);
void LCD_displayString(const char *str);
void LCD_moveCursor(uint8 row, uint8 col);
void LCD_displayStringRowColumn(uint8 row, uint8 col, const char *str);
void LCD_displayIntegerWidth(uint16 value, uint8 width);
void LCD_clearScreen(void);

#endif

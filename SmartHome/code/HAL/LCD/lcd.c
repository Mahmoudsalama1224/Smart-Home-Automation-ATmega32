#include "../../Common/std_types.h"
#include <util/delay.h>
#include <stdlib.h>
#include <string.h>
#include "lcd.h"
#include "lcd_cfg.h"
#include "../../MCAL/GPIO/gpio.h"

void LCD_init(void)
{
    GPIO_setupPinDirection(LCD_RS_PORT_ID, LCD_RS_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(LCD_E_PORT_ID, LCD_E_PIN_ID, PIN_OUTPUT);
    GPIO_setupPortDirection(LCD_DATA_PORT_ID, PORT_OUTPUT);
    _delay_ms(20);
    LCD_sendCommand(LCD_TWO_LINES_EIGHT_BITS_MODE);
    LCD_sendCommand(LCD_CURSOR_OFF);
    LCD_sendCommand(LCD_CLEAR_COMMAND);
    _delay_ms(2);
}

void LCD_sendCommand(uint8 command)
{
    GPIO_writePin(LCD_RS_PORT_ID, LCD_RS_PIN_ID, LOGIC_LOW);
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_HIGH);
    _delay_ms(1);
    GPIO_writePort(LCD_DATA_PORT_ID, command);
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);
    _delay_ms(1);
}

void LCD_displayCharacter(uint8 data)
{
    GPIO_writePin(LCD_RS_PORT_ID, LCD_RS_PIN_ID, LOGIC_HIGH);
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_HIGH);
    _delay_ms(1);
    GPIO_writePort(LCD_DATA_PORT_ID, data);
    _delay_ms(1);
    GPIO_writePin(LCD_E_PORT_ID, LCD_E_PIN_ID, LOGIC_LOW);
    _delay_ms(1);
}

void LCD_displayString(const char *str)
{
    while (*str != 0)
    {
        LCD_displayCharacter(*str);
        str++;
    }
}

void LCD_moveCursor(uint8 row, uint8 col)
{
    static const uint8 row_address[2] = { 0x00, 0x40 };
    if (row > 1) return;
    LCD_sendCommand(LCD_SET_CURSOR_LOCATION | (row_address[row] + col));
}

void LCD_displayStringRowColumn(uint8 row, uint8 col, const char *str)
{
    LCD_moveCursor(row, col);
    LCD_displayString(str);
}

void LCD_displayIntegerWidth(uint16 value, uint8 width)
{
    char buffer[6];
    uint8 length;
    itoa(value, buffer, 10);
    LCD_displayString(buffer);
    length = strlen(buffer);
    while (length < width)
    {
        LCD_displayCharacter(32);
        length++;
    }
}

void LCD_clearScreen(void)
{
    LCD_sendCommand(LCD_CLEAR_COMMAND);
    _delay_ms(2);
}

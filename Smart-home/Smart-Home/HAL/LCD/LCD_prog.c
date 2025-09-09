#include "LCD_int.h"
#include <util/delay.h>

static u8 lcd_mode; // Store LCD mode (4-bit or 8-bit)

void LCD_Init(u8 mode)
{
    lcd_mode = mode; // Save mode for use in other functions

    if (mode == MODE_4_BIT)
    {
        SetPortDirection(LCD_PORT, 0xF3); // set lcd pins directions as output

        _delay_ms(20); // LCD Power on.

        LCD_Cmd(HOME_POS);
        LCD_Cmd(MODE_4_BIT);
        LCD_Cmd(DIS_ON_CURSOR_OFF);
        LCD_Cmd(Cursor_POS);
        LCD_Cmd(INC_CURSOR);
        // LCD_Cmd(SHIFT_RIGHT);
    }
    else
    {
        SetPortDirection(LCD_PORT, 0xFF); // set lcd pins directions as output

        _delay_ms(20); // LCD Power on.

        LCD_Cmd(HOME_POS);
        LCD_Cmd(MODE_8_BIT);
        LCD_Cmd(DIS_ON_CURSOR_OFF);
        LCD_Cmd(Cursor_POS);
        LCD_Cmd(INC_CURSOR);
        // LCD_Cmd(SHIFT_RIGHT);
    }
}

void LCD_Cmd(u8 cmd)
{
    if (lcd_mode == MODE_4_BIT)
    {
        // Send high nibble
        PORTC_REG = (PORTC_REG & 0x0F) | (cmd & 0xF0);

        SetPinValue(LCD_PORT, RS, LOW);

        SetPinValue(LCD_PORT, EN, HIGH);
        _delay_ms(5);
        SetPinValue(LCD_PORT, EN, LOW);
        _delay_ms(2);

        // Send low nibble
        PORTC_REG = (PORTC_REG & 0x0F) | (cmd << 4);

        SetPinValue(LCD_PORT, EN, HIGH);
        _delay_ms(5);
        SetPinValue(LCD_PORT, EN, LOW);
        _delay_ms(2);
    }
    else
    {
        // Send full byte for 8-bit mode
        PORTC_REG = cmd;

        SetPinValue(LCD_PORT, RS, LOW);

        SetPinValue(LCD_PORT, EN, HIGH);
        _delay_ms(5);
        SetPinValue(LCD_PORT, EN, LOW);
        _delay_ms(2);
    }
}

void LCD_Data(u8 data)
{
    if (lcd_mode == MODE_4_BIT)
    {
        // Send high nibble
        PORTC_REG = (PORTC_REG & 0x0F) | (data & 0xF0);

        SetPinValue(LCD_PORT, RS, HIGH);

        SetPinValue(LCD_PORT, EN, HIGH);
        _delay_ms(5);
        SetPinValue(LCD_PORT, EN, LOW);
        _delay_ms(2);

        // Send low nibble
        PORTC_REG = (PORTC_REG & 0x0F) | (data << 4);

        SetPinValue(LCD_PORT, EN, HIGH);
        _delay_ms(5);
        SetPinValue(LCD_PORT, EN, LOW);
        _delay_ms(2);
    }
    else
    {
        // Send full byte for 8-bit mode
        PORTC_REG = data;

        SetPinValue(LCD_PORT, RS, HIGH);

        SetPinValue(LCD_PORT, EN, HIGH);
        _delay_ms(5);
        SetPinValue(LCD_PORT, EN, LOW);
        _delay_ms(2);
    }
}

void LCD_String(u8* str)
{
    while(*str != '\0')
    {
        LCD_Data(*str++);
    }
}

void LCD_Cursor_pos(u8 row, u8 col)
{
    u8 address;

    switch (row)
    {
        case 0:
            address = 0x80 + col; // First row starts at 0x80
            break;
        case 1:
            address = 0xC0 + col; // Second row starts at 0xC0
            break;
//        case 2:
//            address = 0x94 + col; // Third row starts at 0x94
//            break;
//        case 3:
//            address = 0xD4 + col; // Fourth row starts at 0xD4
//            break;
        default:
            address = 0x80; // Fallback to first row if invalid
            break;

    }

    LCD_Cmd(address);

}

void LCD_Clear(void)
{
    LCD_Cmd(CLR_SCR);
}

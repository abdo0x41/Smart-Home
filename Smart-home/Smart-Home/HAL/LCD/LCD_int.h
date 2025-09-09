#ifndef HAL_LCD_LCD_INT_H_
#define HAL_LCD_LCD_INT_H_


#include    "../../LIB/std_types.h"
#include    "../../LIB/bit calc.h"
#include    "../../LIB/dio reg.h"
#include    "../../MCAL/GPIO/GPIO_int.h"


#define  RS         PIN1
#define  EN         PIN2

#define   LCD_PORT  PORTC
#define   D4        PIN4
#define   D5        PIN5
#define   D6        PIN6
#define   D7        PIN7

/******************** Define LCD Instructions *********************/

#define     CLR_SCR             0X01    // Clear Screen
#define     HOME_POS            0X02    // moving the cursor to home position, Reset the display shift
#define     INC_CURSOR          0x06    // Increament the cursor
#define     DIS_ON_CURSOR_OFF   0X0C    // Display on Cursor off ( 0x0E Display on cursor on) (0x0F Display on, Cursor Blinking)
#define     Cursor_POS          0x80    // Setting the cursor position to the beginning of the first line.

#define     MODE_4_BIT          0X28    // Function Set: Mode: 4_bits, font size: 5x10 or 5x8, lines: 2_lines, 1_line
#define     MODE_8_BIT          0x38    // Function Set: Mode: 8_bits, font size: 5x10 or 5x8, lines: 2_lines, 1_line

void LCD_Init(u8 mode);
void LCD_Data(u8 data);
void LCD_Cmd(u8 cmd);
void LCD_String(u8* str);
void LCD_Cursor_pos(u8 row, u8 col);
void LCD_Clear(void);



#endif /* HAL_LCD_LCD_INT_H_ */

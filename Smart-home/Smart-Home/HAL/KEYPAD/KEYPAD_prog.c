#include "KEYPAD_int.h"
#include <util/delay.h>

void keypad_Init(void)
{
    // Configure rows (pins 0-3) as outputs
    SetPinDirection(KEYPAD_PORT, PIN0, OUTPUT);
    SetPinDirection(KEYPAD_PORT, PIN1, OUTPUT);
    SetPinDirection(KEYPAD_PORT, PIN2, OUTPUT);
    SetPinDirection(KEYPAD_PORT, PIN3, OUTPUT);


    // Configure columns (pins 4-6) as inputs with pull-ups
    SetPinDirection(KEYPAD_PORT, PIN4, INPUT);
    SetPinDirection(KEYPAD_PORT, PIN5, INPUT);
    SetPinDirection(KEYPAD_PORT, PIN6, INPUT);

    SetPinValue(KEYPAD_PORT, PIN4, INPUT);
    SetPinValue(KEYPAD_PORT, PIN5, INPUT);
    SetPinValue(KEYPAD_PORT, PIN6, INPUT);


}

u8 Pressed_KeyPad(void)
{

    u8 keys_arr[4][3] = {{'1', '2', '3'},
                         {'4', '5', '6'},
                         {'7', '8', '9'},
                         {'*', '0', '#'}};


    for(u8 row = 0; row < ROW; row++)
    {
    	SetPinValue(KEYPAD_PORT, row, LOW);

        for(u8 col = 0; col < COL; col++)
        {
            if((GET_BIT(PORTC_REG, (col+4))) == 0)
            {
                _delay_ms(20); // Increase debounce delay
                while((GET_BIT(PORTC_REG, (col+4))) == 0); // Wait for release
                return keys_arr[row][col];
            }
        }

       SetPinValue(KEYPAD_PORT, row, HIGH);
    }

    return 0xFF;
}

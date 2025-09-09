#ifndef HAL_KEYPAD_KEYPAD_INT_H_
#define HAL_KEYPAD_KEYPAD_INT_H_

#include  "../../LIB/std_types.h"
#include  "../../LIB/bit calc.h"
#include  "../../LIB/dio reg.h"
#include  "../../MCAL/GPIO/GPIO_int.h"

#define     KEYPAD_PORT     PORTC
#define     ROW             4
#define     COL             3

void keypad_Init(void);
u8 Pressed_KeyPad(void);



#endif /* HAL_KEYPAD_KEYPAD_INT_H_ */

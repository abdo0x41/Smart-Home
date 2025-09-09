#ifndef GPIO_INT_H_
#define GPIO_INT_H_


#include "../../LIB/std_types.h"

/********************** Pins Mode ************************/

#define     INPUT       0
#define     OUTPUT      1

/********************** Pins status ************************/

#define     LOW         0
#define     HIGH        1

/********************** Ports Number ************************/

#define     PORTA       0
#define     PORTB       1
#define     PORTC       2
#define     PORTD       3

/********************** Pins Number ************************/

#define     PIN0        0
#define     PIN1        1
#define     PIN2        2
#define     PIN3        3
#define     PIN4        4
#define     PIN5        5
#define     PIN6        6
#define     PIN7        7

/********************** Ports & Pins interface functions ************************/

void SetPinDirection(u8 PORT, u8 PIN, u8 Direction);
void SetPinValue(u8 PORT, u8 PIN, u8 VALUE);
u8   GetPinValue(u8 PORT, u8 PIN);
void SetPortDirection(u8 PORT, u8 DIRECTION);
void SetPortValue(u8 PORT, u8 Value);
u8   GetPortValue(u8 Port);




#endif
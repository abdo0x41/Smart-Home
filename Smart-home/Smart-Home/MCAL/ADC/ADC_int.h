#ifndef ADC_INT_H_
#define ADC_INT_H_

#include "../../LIB/std_types.h"
#include "../GPIO/GPIO_int.h"



#define		ADC0		PIN0
#define		ADC1		PIN1
#define		ADC2		PIN2
#define		ADC3		PIN3
#define		ADC4		PIN4
#define		ADC5		PIN5
#define		ADC6		PIN6
#define		ADC7		PIN7

// ADC Control and Status Register A – ADCSRA (pins)
#define		ADPS0		PIN0
#define		ADPS1		PIN1
#define		ADPS2		PIN2
#define		ADIF		PIN4
#define		ADEN		PIN7
#define		ADSC		PIN6


#define		REFS0		PIN6
#define		REFS1		PIN7




void ADC_init(void);
u16 ADC_prog(u8 data);


#endif

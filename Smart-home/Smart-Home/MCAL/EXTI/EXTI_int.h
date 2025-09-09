#ifndef MCAL_EXTI_EXTI_INT_H_
#define MCAL_EXTI_EXTI_INT_H_

#include "../../LIB/std_types.h"

#define EXTI_LINE0		0
#define EXTI_LINE1		1
#define EXTI_LINE2		2


/*
 * just comment the line to disable line Interrupt.
 *
 * */

#define	EXIT_LINE0_ENABLE      //-> PD2
#define	EXIT_LINE1_ENABLE      //-> PD3
#define	EXIT_LINE2_ENABLE      //-> PB2


/* EXTERNAL INTERRUPT 0 BITS*/
#define		INT0	6
#define		ISC00	0
#define		ISC01	1
#define		INTF0	6

/* EXTERNAL INTERRUPT 1 BITS*/
#define		INT1	7
#define		ISC10	2
#define		ISC11	3
#define		INTF1	7

/* EXTERNAL INTERRUPT 2 BITS*/
#define		INT2	5
#define		ISC2	2
#define		INTF2	5



#define EXTI_FALLING_EDGE	0
#define EXTI_RISING_EDGE	1
#define EXTI_LOW_LEVEL		2
#define EXTI_ON_CHANGE		3


/*
 * OPTIONS:-
 * 		EXTI_FALLING_EDGE
 * 		EXTI_RISING_EDGE
 *		EXTI_LOW_LEVEL
 *		EXTI_ON_CHANGE
 */
#define EXTI_LINE0_MODE			EXTI_RISING_EDGE
#define EXTI_LINE1_MODE			EXTI_RISING_EDGE

/*
 * OPTIONS:-
 * 		EXTI_FALLING_EDGE
 * 		EXTI_RISING_EDGE
 */

#define EXTI_LINE2_MODE 		EXTI_RISING_EDGE


/****************** Functions Declaration **********************/

void EXTI_Init( void );
void EXTI_Enable( u8 SenseMode , u8 Line);
void EXTI_Disable( u8 Line );
void EXTI_ClearFlag( u8 Line );

#define		NULL		0

void (*EXTI_CallVecT[3])(void);

void EXTI_CallISR( void (*Copy_pCallISR) (void) , u8 EXTILine);

void __vector_1(void) __attribute__((signal));
void __vector_2(void) __attribute__((signal));
void __vector_3(void) __attribute__((signal));



#endif /* MCAL_EXTI_EXTI_INT_H_ */

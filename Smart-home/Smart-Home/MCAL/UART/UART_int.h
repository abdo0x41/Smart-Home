
#ifndef MCAL_UART_UART_INT_H_
#define MCAL_UART_UART_INT_H_

#include "../../LIB/std_types.h"

#define  	FOSC		16000000UL
#define		BAUD		9600
#define		UBRR_VALUE	(FOSC/16/BAUD-1)



/*---------------------- Define UCSRA BITS ---------------------*/

#define 	MPCM		0 // Multi Processor Communication Mode
#define		U2X			1 // Double speed
#define		PE			2 // Parity Error
#define		DOR			3 // Data OverRun
#define		FE			4 // Frame Error
#define		UDRE		5 // USART Data Register Empty
#define		TXC			6 // Transmit Complete
#define		RXC			7 // Receive Complete

/*---------------------- Define UCSRB BITS ---------------------*/

#define		TXB8		0 // Transmit Data Bit 8
#define		RXB8		1 // Receive Data Bit 8
#define		UCSZ2		2 // Character Size
#define		TXEN 		3 // Transmitter Enable
#define		RXEN		4 // Receiver Enable
#define		UDRIE		5 // USART Data Register Empty Interrupt Enable
#define		TXCIE		6 // Tx Complete Interrupt Enable
#define		RXCIE		7 // Rx Complete Interrupt Enable

/*---------------------- Define UCSRB BITS ---------------------*/

#define		UCPOL		0 // USART Clock Polarity
#define		UCSZ0		1 // Character Size 0
#define		UCSZ1		2 // Character Size 1
#define		USBS		3 // USART Stop Bit Select
#define		UPM0		4 // USART Parity Mode 0
#define		UPM1		5 // USART parity Mode 1
#define		UMSEL  		6 // USART Mode Select
#define		URSEL		7 // USART Register Select



void  USART_init(void);
void  USART_transmit(u8 data);


void  USART_slaveinit(void);
u8  USART_Receive(void);

#endif /* MCAL_UART_UART_INT_H_ */

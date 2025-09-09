/*
 * UART_prog.c
 *
 *  Created on: Aug 31, 2025
 *      Author: abdo
 */

#include "../../LIB/bit calc.h"
#include "../../LIB/dio reg.h"
#include "../GPIO/GPIO_int.h"
#include "UART_int.h"

void  USART_init(void)
{

	SetPinDirection(PORTD, PIN1, OUTPUT); // set TX pin as output.

	// Settings of BaudRate

	UBRRH_REG = (u8) (UBRR_VALUE >> 8);
	UBRRL_REG = (u8) UBRR_VALUE;

	// Enable TXEN
	SET_BIT(UCSRB_REG, TXEN);
//	SET_BIT(UCSRB_REG, RXEN); // Enable Receiver

	// Set Charater Size 8-bit.
	SET_BIT(UCSRC_REG, URSEL);
	SET_BIT(UCSRC_REG, UCSZ0);
	SET_BIT(UCSRC_REG, UCSZ1);
	CLR_BIT(UCSRB_REG, UCSZ2);

	// Enable The Global Interrupt
//	SET_BIT(SREG_REG, 7);
//	SET_BIT(UCSRB_REG, TXCIE); // Enable Interrupt On the TXC Flag.

}

void  USART_transmit(u8 Data)
{
	while(!(GET_BIT(UCSRA_REG, UDRE)));

	UDR_REG = Data;

}


void USART_slaveinit(void)
{
    // Baud rate setup
    UBRRH_REG = (u8)(UBRR_VALUE >> 8);
    UBRRL_REG = (u8)UBRR_VALUE;

    // Enable RX and TX
    SET_BIT(UCSRB_REG, RXEN);
//    SET_BIT(UCSRB_REG, TXEN);

    // Set frame: 8 data bits, 1 stop bit
    SET_BIT(UCSRC_REG, URSEL);  // Enable access to UCSRC
    SET_BIT(UCSRC_REG, UCSZ0);
    SET_BIT(UCSRC_REG, UCSZ1);
    CLR_BIT(UCSRB_REG, UCSZ2);

    // Optionally enable RX complete interrupt if you want interrupt-driven RX
    // SET_BIT(UCSRB_REG, RXCIE);
}

u8 USART_Receive(void)
{
	u8 received_data = 0;

    while(!(GET_BIT(UCSRA_REG, RXC)));

    return received_data = UDR_REG;
}



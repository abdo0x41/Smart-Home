/*
 * SPI_prog.c
 *
 *  Created on: Aug 31, 2025
 *      Author: abdo
 */

#include "../../LIB/dio reg.h"
#include "../../LIB/bit calc.h"
#include "../GPIO/GPIO_int.h"
#include "SPI_int.h"
#include "util/delay.h"

void SPI_MasterInit(void)
{
	// set MOSI, SS, SCK pins as output.
	SetPinDirection(PORTB, MOSI, OUTPUT);
	SetPinDirection(PORTB, SCK, OUTPUT);
	SetPinDirection(PORTB, SS, OUTPUT);


	// Enable SPI, Master, Set Clock rate fck/16.
	SET_BIT(SPCR_REG, SPE);
	SET_BIT(SPCR_REG, MSTR);
	SET_BIT(SPCR_REG, SPR0);
	CLR_BIT(SPCR_REG, SPR1);

}

void SPI_MasterSend(u8 data)
{
	SPDR_REG = data;

	// Wait till transmission complete.
	while((GET_BIT(SPSR_REG, SPIF)) == 0);

	_delay_us(10);
}



void SPI_SlaveInit(void)
{
	// set MISO as output
	SetPinDirection(PORTB, MISO, OUTPUT);

	// Enable SPI
	SET_BIT(SPCR_REG, SPE);

}

u8 	 SPI_SlaveReceive(void)
{

	// Wait for receive data is done.
	while(!(GET_BIT(SPSR_REG, SPIF)));
	// return data register.
	return SPDR_REG;
}

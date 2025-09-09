/*
 * SPI_int.h
 *
 *  Created on: Aug 31, 2025
 *      Author: abdo
 */

#ifndef MCAL_SPI_SPI_INT_H_
#define MCAL_SPI_SPI_INT_H_

#include "../../LIB/std_types.h"

#define		SS		PIN4
#define		MOSI	PIN5
#define		MISO	PIN6
#define 	SCK		PIN7

#define		SPIE	PIN7
#define		SPE		PIN6
#define		DORD	PIN5
#define		MSTR	PIN4
#define		CPOL	PIN3
#define		CPHA	PIN2
#define		SPR1	PIN1
#define		SPR0	PIN0

#define		SPIF	PIN7

void SPI_MasterInit(void);
void SPI_MasterSend(u8 data);


void SPI_SlaveInit(void);
u8 	 SPI_SlaveReceive(void);


#endif /* MCAL_SPI_SPI_INT_H_ */

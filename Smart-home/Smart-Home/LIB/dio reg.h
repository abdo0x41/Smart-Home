/****************************
 * 
 * File : Dio regesters all regesters and peripheral addresses are consisting.
 * Author: Abdulrahman
 * Date : 25 july 2025
 * Email : abdelrahman0x41@gmail.com
 * 
 * *************************************/


#ifndef  DIO_REG_H
#define  DIO_REG_H

#include "std_types.h"

// ======================== DIO Registers ========================
#define     PORTA_REG   *((volatile u8*) 0x3B)
#define     DDRA_REG    *((volatile u8*) 0x3A)
#define     PINA_REG    *((volatile u8*) 0x39)

#define     PORTB_REG   *((volatile u8*) 0x38)
#define     DDRB_REG    *((volatile u8*) 0x37)
#define     PINB_REG    *((volatile u8*) 0x36)

#define     PORTC_REG   *((volatile u8*) 0x35)
#define     DDRC_REG    *((volatile u8*) 0x34)
#define     PINC_REG    *((volatile u8*) 0x33)

#define     PORTD_REG   *((volatile u8*) 0x32)
#define     DDRD_REG    *((volatile u8*) 0x31)
#define     PIND_REG    *((volatile u8*) 0x30)


// ======================== USART Registers ========================
#define     UDR_REG     *((volatile u8*) 0x2C)
#define     UCSRA_REG   *((volatile u8*) 0x2B)
#define     UCSRB_REG   *((volatile u8*) 0x2A)
#define     UCSRC_REG   *((volatile u8*) 0x40) // Shared with UBRRH, set URSEL bit
#define     UBRRH_REG   *((volatile u8*) 0x40)
#define     UBRRL_REG   *((volatile u8*) 0x29)


// ======================== SPI Registers ========================
#define     SPDR_REG    *((volatile u8*) 0x2F)
#define     SPSR_REG    *((volatile u8*) 0x2E)
#define     SPCR_REG    *((volatile u8*) 0x2D)


// ======================== TWI (I2C) Registers ========================
#define     TWBR_REG    *((volatile u8*) 0x20)
#define     TWSR_REG    *((volatile u8*) 0x21)
#define     TWAR_REG    *((volatile u8*) 0x22)
#define     TWDR_REG    *((volatile u8*) 0x23)
#define     TWCR_REG    *((volatile u8*) 0x56)


// ======================== Timer 0 Registers ========================
#define     TCCR0_REG   *((volatile u8*) 0x53)
#define     TCNT0_REG   *((volatile u8*) 0x52)
#define     OCR0_REG    *((volatile u8*) 0x5C)


// ======================== Timer 1 Registers ========================
#define     TCCR1A_REG  *((volatile u8*) 0x4F)
#define     TCCR1B_REG  *((volatile u8*) 0x4E)
#define     TCNT1H_REG  *((volatile u8*) 0x4D)
#define     TCNT1L_REG  *((volatile u8*) 0x4C)
#define 	TCNT1_REG	*((volatile u16*)0X4C)
#define     OCR1AH_REG  *((volatile u8*) 0x4B)
#define     OCR1AL_REG  *((volatile u8*) 0x4A)
#define 	OCR1A_REG	*((volatile u16*)0X4A)
#define     OCR1BH_REG  *((volatile u8*) 0x49)
#define     OCR1BL_REG  *((volatile u8*) 0x48)
#define 	OCR1B_REG	*((volatile u16*)0X48)
#define     ICR1H_REG   *((volatile u8*) 0x47)
#define     ICR1L_REG   *((volatile u8*) 0x46)
#define 	ICR1_REG	*((volatile u16*)0X46)


// ======================== Timer 2 Registers ========================
#define     TCCR2_REG   *((volatile u8*) 0x45)
#define     TCNT2_REG   *((volatile u8*) 0x44)
#define     OCR2_REG    *((volatile u8*) 0x43)
#define     ASSR_REG    *((volatile u8*) 0x42)


// ======================== Timer Interrupt Control Registers ========================
#define     TIMSK_REG   *((volatile u8*) 0x59)
#define     TIFR_REG    *((volatile u8*) 0x58)


// ======================== ADC Registers ========================
#define     ADMUX_REG   *((volatile u8*) 0x27)
#define     ADCSRA_REG  *((volatile u8*) 0x26)
#define     ADCH_REG    *((volatile u8*) 0x25)
#define     ADCL_REG    *((volatile u8*) 0x24)


// ======================== EEPROM Registers ========================
#define     EEARH_REG   *((volatile u8*) 0x3F)
#define     EEARL_REG   *((volatile u8*) 0x3E)
#define     EEDR_REG    *((volatile u8*) 0x3D)
#define     EECR_REG    *((volatile u8*) 0x3C)


// ======================== Watchdog Timer Registers ========================
#define     WDTCR_REG   *((volatile u8*) 0x41)


// ======================== External Interrupt Registers ========================
#define     SREG_REG    *((volatile u8*) 0x5F)
#define     GICR_REG    *((volatile u8*) 0x5B)
#define     GIFR_REG    *((volatile u8*) 0x5A)
#define     MCUCR_REG   *((volatile u8*) 0x55)
#define     MCUCSR_REG  *((volatile u8*) 0x54)


// ======================== Analog Comparator Registers ========================
#define     SFIOR_REG   *((volatile u8*) 0x50)
#define     ACSR_REG    *((volatile u8*) 0x28)


#endif

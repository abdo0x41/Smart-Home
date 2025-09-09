/****************************
 * 
 * File : Bit Calculation to (set, toggel, clear, read) bits.
 * Author: Abdulrahman
 * Date : 25 july 2025
 * Email : abdelrahman0x41@gmail.com
 * 
 * *************************************/


#ifndef BIT_CALC_H
#define BIT_CALC_H

/********************** Set Bit ***********************/

#define     SET_BIT(REG, BIT)       (REG |=(1 << BIT))

/********************** Toggle Bit ***********************/

#define     TOG_BIT(REG, BIT)       (REG ^=(1 << BIT))

/********************** Clear Bit ***********************/

#define     CLR_BIT(REG, BIT)       (REG &=(~(1 << BIT)))

/********************** Read Bit ***********************/

#define     GET_BIT(REG, BIT)       ((REG &(1 << BIT)) != 0)


#endif
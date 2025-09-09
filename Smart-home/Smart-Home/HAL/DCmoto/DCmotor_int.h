/*
 * DCmotor_int.h
 *
 *  Created on: Sep 5, 2025
 *      Author: abdo
 */


#ifndef DCMOTOR_INT_H_
#define DCMOTOR_INT_H_

#include "../../LIB/std_types.h"

/* -------- Configuration -------- */

// Motor Control Pins
#define DCMOTOR_PORT        PORTB
#define DCMOTOR_IN1_PIN     PIN1
#define DCMOTOR_IN2_PIN     PIN2
#define DCMOTOR_EN_PIN      PIN3   // OC0 (PWM output)

/* -------- API Prototypes -------- */

/**
 * @brief Initialize DC Motor pins and Timer0 PWM.
 *        - Sets IN1, IN2, EN pins as output
 *        - Initializes Timer0 in PWM mode
 */
void DCMOTOR_Init(void);

/**
 * @brief Rotate motor clockwise with given speed.
 * @param speed: Duty cycle (0–255). 0 = stop, 255 = max speed
 */
void DCMOTOR_RotateCW(u8 speed);

/**
 * @brief Rotate motor counter-clockwise with given speed.
 * @param speed: Duty cycle (0–255). 0 = stop, 255 = max speed
 */
void DCMOTOR_RotateCCW(u8 speed);

/**
 * @brief Stop motor (sets EN=0).
 */
void DCMOTOR_Stop(void);

#endif /* DCMOTOR_INT_H_ */




/*
 * DCmotor_prog.c
 *
 *  Created on: Sep 5, 2025
 *      Author: abdo
 */


#include "DCmotor_int.h"
#include "../../LIB/dio reg.h"
#include "../../MCAL/GPIO/GPIO_int.h"
#include "../../MCAL/TIMER/TIMER_int.h"   // Your Timer0 driver

void DCMOTOR_Init(void)
{
    // Set motor control pins as output
    SetPinDirection(DCMOTOR_PORT, DCMOTOR_IN1_PIN, OUTPUT);
    SetPinDirection(DCMOTOR_PORT, DCMOTOR_IN2_PIN, OUTPUT);
    SetPinDirection(DCMOTOR_PORT, DCMOTOR_EN_PIN, OUTPUT);

    // Initialize Timer0 in Fast PWM mode (configured in timer0 config)
    TIMER0_Init();
}

void DCMOTOR_RotateCW(u8 speed)
{
    // IN1=1, IN2=0 → clockwise
    SetPinValue(DCMOTOR_PORT, DCMOTOR_IN1_PIN, HIGH);
    SetPinValue(DCMOTOR_PORT, DCMOTOR_IN2_PIN, LOW);

    // Apply speed with PWM
    TIMER0_SetCTC(speed);
}

void DCMOTOR_RotateCCW(u8 speed)
{
    // IN1=0, IN2=1 → counter-clockwise
    SetPinValue(DCMOTOR_PORT, DCMOTOR_IN1_PIN, LOW);
    SetPinValue(DCMOTOR_PORT, DCMOTOR_IN2_PIN, HIGH);

    // Apply speed with PWM
    TIMER0_SetCTC(speed);
}

void DCMOTOR_Stop(void)
{
    // Disable motor
    SetPinValue(DCMOTOR_PORT, DCMOTOR_IN1_PIN, LOW);
    SetPinValue(DCMOTOR_PORT, DCMOTOR_IN2_PIN, LOW);

    // PWM = 0%
    TIMER0_SetCTC(0);
}

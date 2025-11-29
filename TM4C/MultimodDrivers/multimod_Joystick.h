/*
 * multimod_Joystick.h
 *
 *  Created on: Oct 14, 2025
 *      Author: Maddie
 */

#ifndef MULTIMODDRIVERS_MULTIMOD_JOYSTICK_H_
#define MULTIMODDRIVERS_MULTIMOD_JOYSTICK_H_


#include <stdint.h>
#include <stdbool.h>

#include <inc/tm4c123gh6pm.h>
#include <inc/hw_memmap.h>
#include <inc/hw_types.h>

#include <driverlib/interrupt.h>
#include <driverlib/sysctl.h>
#include <driverlib/gpio.h>
#include <driverlib/adc.h>

#define JOY_X_PIN    GPIO_PIN_3
#define JOY_Y_PIN    GPIO_PIN_2
#define JOY_S_PIN    GPIO_PIN_2

#define SS3     3
#define SS2     2
#define SS1     1
#define SS0     0

void JOYSTICK_Init();
void JOYSTICK_IntEnable();
void JOYSTICK_GetXY(int16_t *dataOut);

void GPIOD_Handler(void);


#endif /* MULTIMODDRIVERS_MULTIMOD_JOYSTICK_H_ */

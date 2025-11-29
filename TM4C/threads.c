// G8RTOS_Threads.c
// Date Created: 2023-07-25
// Date Updated: 2025-07-09
// Defines for thread functions.

/************************************Includes***************************************/

#include "./threads.h"
#include "MiscFunctions/Signals/inc/goertzel.h"
#include "G8RTOS/G8RTOS_Scheduler.h"
#include "G8RTOS/G8RTOS_IPC.h"
#include "graphics/GFX_Library.h"
#include <string.h>
#include <math.h>

#include "driverlib/timer.h"
/************************************Includes***************************************/

/*************************************Defines***************************************/

/*************************************Defines***************************************/

/********************************Public Functions***********************************/




//===============================Background Threads=================================


//===============================Background Threads=================================

//===============================Periodic Threads=================================


//===============================Periodic Threads=================================

//===============================Aperiodic Threads================================
void Mic_Handler() {
    ADCIntClear(ADC0_BASE, 1);

}



void DAC_Timer_Handler(void) {

    // clear the timer interrupt
    uint32_t status = TimerIntStatus(TIMER1_BASE, true);
    TimerIntClear(TIMER1_BASE, status);

}


void GPIOE_Handler(void){
    GPIOIntClear(GPIO_PORTE_BASE, GPIO_INT_PIN_4);

}

void GPIOD_Handler(void){
    GPIOIntClear(GPIO_PORTD_BASE, GPIO_INT_PIN_2);

}

void UART_Beagle_Handler(void){
    uint32_t status = UARTIntStatus(UART4_BASE, true);
    UARTIntClear(UART4_BASE, status);

}

void UART_BLE_Handler(void){
    uint32_t status = UARTIntStatus(UART3_BASE, true);
    UARTIntClear(UART3_BASE, status);

}
//===============================Aperiodic Threads================================

/********************************Public Functions***********************************/

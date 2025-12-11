// threads.h
// Date Created: 2023-07-26
// Date Updated: 2023-07-26
// Threads

#ifndef THREADS_H_
#define THREADS_H_

/************************************Includes***************************************/

#include "./G8RTOS/G8RTOS_Semaphores.h"
#include "./MultimodDrivers/multimod.h"
#include "graphics/tftsdio.h"
#include "MiscFunctions/sine_table.h"
/************************************Includes***************************************/
Console boot_con;
/***********************************Semaphores**************************************/
//
semaphore_t sem_UART;
semaphore_t sem_I2C;

semaphore_t sem_JoystickButton;
semaphore_t sem_MultimodButton;

semaphore_t sem_TFT;

semaphore_t sem_Beagle_UART;

/***********************************Semaphores**************************************/


/********************************Thread Functions***********************************/
void idle(void);

void configShare_thread(void);
void signaladjuster_thread(void);
void display_thread(void);
void spectrum_thread(void);
void magnitude_thread(void);

void Poll_Joystick(void);

void DAC_Timer_Handler(void);
void UART_Beagle_Handler(void);
void UART_DMA_Handler(void);
/********************************Thread Functions***********************************/


#endif /* THREADS_H_ */


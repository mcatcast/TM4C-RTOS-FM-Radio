
/************************************Includes***************************************/
#include <stdint.h>
#include <stdbool.h>

#include <inc/tm4c123gh6pm.h>
#include <inc/hw_memmap.h>
#include <inc/hw_types.h>

#include <driverlib/interrupt.h>
#include <driverlib/sysctl.h>
#include <G8RTOS/G8RTOS.h>


#include "./MultimodDrivers/multimod.h"

#include "./threads.h"
#include "graphics/tftsdio.h"
/************************************Includes***************************************/

/*************************************Defines***************************************/
#define delay_0_1_s     1600000
#define delay_500_ms    1600000*5
#define delay_1_s    16000000
#define delay_100_us    1600
#define delay_1_ms    1600*10
/*************************************Defines***************************************/

/********************************Public Variables***********************************/

/********************************Public Variables***********************************/

/********************************Public Functions***********************************/

/********************************Public Functions***********************************/

/************************************MAIN*******************************************/

int main(void) {

    // sysclock
    SysCtlClockSet(SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);
//    SysCtlClockFreqSet(
//        SYSCTL_OSC_MAIN | SYSCTL_USE_PLL | SYSCTL_XTAL_25MHZ |
//        SYSCTL_CFG_VCO_480,   // 480 MHz VCO
//        120000000
//    );


    float x = 0.0f;
    x += 0.1f;
    // Device Inits
    /**************/
    multimod_init();
    /**************/
    SysCtlDelay(delay_1_ms);

    // G8RTOS Init
    /**************/
    G8RTOS_Init();
    /**************/
    SysCtlDelay(delay_1_ms);


    // Semaphore Init
    /**************/
    G8RTOS_InitFIFO(0);
    G8RTOS_InitFIFO(1);
    G8RTOS_InitFIFO(2);
    G8RTOS_InitFIFO(3);
    G8RTOS_InitFIFO(4);

    G8RTOS_InitSemaphore(&sem_TFT, 1);
    G8RTOS_InitSemaphore(&sem_I2C, 1);

    G8RTOS_InitSemaphore(&sem_Beagle_UART, 0);
    /**************/
    SysCtlDelay(delay_1_ms);


    // Add Threads
    /**************/
    G8RTOS_AddThread(idle, 200, "idle");
    G8RTOS_AddThread(display_thread, 10, "display");
    G8RTOS_AddThread(configShare_thread, 10, "share data");
    G8RTOS_AddThread(signaladjuster_thread, 10, "adjust data");


    G8RTOS_Add_PeriodicEvent(Poll_Joystick, 100, 50);

    G8RTOS_Add_APeriodicEvent(GPIOE_Handler, 5, INT_GPIOE);
//    G8RTOS_Add_APeriodicEvent(UART_DMA_Handler, 2, INT_UART4);
//    G8RTOS_Add_APeriodicEvent(SSI2_DMA_Handler, 3, INT_SSI2);

    /**************/
    SysCtlDelay(delay_1_ms);

    ST7789_Fill(0x0000);



    // G8RTOS Launch
    /**************/
    G8RTOS_Launch();
    /**************/

    while (1);
}

/************************************MAIN*******************************************/

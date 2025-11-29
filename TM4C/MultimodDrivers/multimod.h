#ifndef MULTIMOD_H_
#define MULTIMOD_H_

#include "multimod_uart.h"
#include "multimod_i2c.h"
#include "multimod_spi.h"
#include "multimod_BMI160.h"
#include "multimod_OPT3001.h"
#include "multimod_ST7789.h"
#include "multimod_LaunchpadLED.h"
#include "multimod_LaunchpadButtons.h"
#include "multimod_Joystick.h"
#include "multimod_PCA9555.h"
#include "multimod_PCA9956b.h"
#include "multimod_mic.h"
#include "multimod_dac.h"

static void multimod_init() {
    UART_Init();

    UARTprintf("Multimod Init\n");
    UARTprintf("================\n\n");

    UARTprintf("Screen Init... ");
    ST7789_Init();
    UARTprintf("Okay\n");

    UARTprintf("BMI Init... ");
    BMI160_Init();
    UARTprintf("Okay\n");

//    UARTprintf("BMI Init... ");
//    OPT3001_Init();
//    UARTprintf("Okay\n");

    UARTprintf("Joystick Init... ");
    JOYSTICK_Init();
//    JOYSTICK_IntEnable();
    UARTprintf("Okay\n");

    UARTprintf("PCA9555 Int Init... ");
    PCA9555_Int_Init();
    UARTprintf("Okay\n");

    UARTprintf("PCA9956 Init... ");
    PCA9956b_Init();
    UARTprintf("Okay\n");

    UARTprintf("Mic Init... ");
    MultimodMic_Init();
    UARTprintf("Okay\n");

    UARTprintf("DAC Init... ");
    MutimodDAC_Init();
    UARTprintf("Okay\n");

}



#endif /* MULTIMOD_H_ */

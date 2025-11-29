/*
 * multimod_Joystick.c
 *
 *  Created on: Oct 14, 2025
 *      Author: Maddie
 */



#include "MultimodDrivers/multimod_Joystick.h"


void JOYSTICK_Init(){
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);

    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOD)){

    }

    GPIOPinTypeGPIOInput(GPIO_PORTD_BASE, JOY_S_PIN); // joystick push


    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);

    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE)){

    }


    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);

    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)){

    }


    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC1);

    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC1)){

    }

    GPIOPinTypeADC(GPIO_PORTE_BASE, JOY_X_PIN);
    GPIOPinTypeADC(GPIO_PORTE_BASE, JOY_Y_PIN);
//
//    GPIOPinConfigure(GPIO_PCTL_PE3_AIN0);
//    GPIOPinConfigure(GPIO_PCTL_PE2_AIN1);

    ADCSequenceConfigure(ADC0_BASE, SS3, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(ADC0_BASE, SS3, 0, ADC_CTL_IE | ADC_CTL_CH0 | ADC_CTL_END);
    ADCSequenceEnable(ADC0_BASE, 3);
    ADCIntClear(ADC0_BASE, 3);

    ADCSequenceConfigure(ADC1_BASE, SS3, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(ADC1_BASE, SS3, 0, ADC_CTL_IE | ADC_CTL_CH1 | ADC_CTL_END);
    ADCSequenceEnable(ADC1_BASE, 3);
    ADCIntClear(ADC1_BASE, 3);

    return;
}




void JOYSTICK_GetXY(int16_t *dataOut){
    ADCProcessorTrigger(ADC0_BASE, 3);
    ADCProcessorTrigger(ADC1_BASE, 3);

    while(!ADCIntStatus(ADC0_BASE, 3, false)) {

    }
    while(!ADCIntStatus(ADC1_BASE, 3, false)) {

    }

    uint32_t rawData[2];

    ADCSequenceDataGet(ADC0_BASE, 3, &rawData[0]);
//    dataOut[1] = 0;
    ADCSequenceDataGet(ADC1_BASE, 3, &rawData[1]);

    // center data at joystick center
    dataOut[0] = -((int16_t)rawData[0] - 2048);
    dataOut[1] = (int16_t)rawData[1] - 2048;


    ADCIntClear(ADC0_BASE, 3);
    ADCIntClear(ADC1_BASE, 3);

    return;

}



void JOYSTICK_IntEnable(){
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOD)) {

    }
    GPIOIntRegister(GPIO_PORTD_BASE, GPIOD_Handler);
    GPIOIntTypeSet(GPIO_PORTD_BASE, JOY_S_PIN, GPIO_FALLING_EDGE);

    GPIOIntEnable(GPIO_PORTD_BASE, GPIO_INT_PIN_2);
    IntEnable(INT_GPIOD);
}



#include <stdint.h>
#include <stdbool.h>
#include "inc/tm4c123gh6pm.h"
#include "driverlib/udma.h"
#include "driverlib/sysctl.h"
#include "driverlib/interrupt.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"
#include "../multimod_beagle_audio.h"
#include "../multimod_uart.h"
#include "../multimod_spi.h"


__attribute__((aligned(4))) volatile uint8_t audioBufferA[AUDIO_BUFFER_SIZE];
__attribute__((aligned(4))) volatile uint8_t audioBufferB[AUDIO_BUFFER_SIZE];


__attribute__((aligned(1024))) uint8_t ucControlTable[1024];



volatile uint8_t currentDMABuffer = 0;   // 0 = A, 1 = B
volatile bool bufferReady[2] = {false, false};

volatile bool ssiDMAActive = false;
volatile bool csAsserted = false;


void Beagle_UART_DMA_init(void){

    // UART Init
    //====================
    UART_Beaglebone_Init();

    UARTDisable(UART4_BASE);
    UARTFIFOEnable(UART4_BASE);
    UARTFIFOLevelSet(UART4_BASE, UART_FIFO_TX4_8, UART_FIFO_RX4_8); // half full fifo
    UARTEnable(UART4_BASE);
    //====================


    // Enable uDMA
    //====================
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UDMA);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_UDMA)) {

    }
    uDMAEnable();
    uDMAControlBaseSet(ucControlTable);
    //====================


    //====================

    // assign uart4 to ch18
    uDMAChannelAssign(UDMA_CH18_UART4RX);


    // Disable unnecessary attributes
    uDMAChannelAttributeDisable(UDMA_CH18_UART4RX,
//                                UDMA_ATTR_ALTSELECT |
//                                UDMA_ATTR_USEBURST |
//                                UDMA_ATTR_HIGH_PRIORITY |
                                UDMA_ATTR_REQMASK);
    uDMAChannelAttributeEnable(UDMA_CH18_UART4RX,
                               UDMA_ATTR_USEBURST);



    uDMAChannelControlSet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT,
                          UDMA_SIZE_8 | UDMA_SRC_INC_NONE | UDMA_DST_INC_8 | UDMA_ARB_8);

//    uDMAChannelControlSet(UDMA_CH18_UART4RX | UDMA_ALT_SELECT,
//                          UDMA_SIZE_8 | UDMA_SRC_INC_NONE | UDMA_DST_INC_8 | UDMA_ARB_8);


    uDMAChannelTransferSet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT,
                           UDMA_MODE_BASIC,
                           (void *)(UART4_BASE + 0x000),
                           (void *)audioBufferA,
                           AUDIO_BUFFER_SIZE);


//    uDMAChannelTransferSet(UDMA_CH18_UART4RX | UDMA_ALT_SELECT,
//                           UDMA_MODE_PINGPONG,
//                           (void *)(UART4_BASE + 0x000), // pain and suffering holy shit (UART4_DR_R goes to 0 when used like this)
//                           (void *)audioBufferB,
//                           AUDIO_BUFFER_SIZE);


    UARTIntRegister(UART4_BASE, UART_DMA_Handler);
    UARTIntEnable(UART4_BASE, UART_INT_DMARX);
    UARTDMAEnable(UART4_BASE, UART_DMA_RX);

    // Enable DMA channel
    uDMAChannelEnable(UDMA_CH18_UART4RX);
}

void Beagle_SSI_DMA_Init(void){

//    uDMAChannelAssign(UDMA_CH30_SW);

//    uDMAChannelAttributeDisable(UDMA_CH30_SW, UDMA_ATTR_ALL);
//
//    uDMAChannelControlSet(UDMA_CH30_SW | UDMA_PRI_SELECT,
//                              UDMA_SIZE_16
//                              | UDMA_SRC_INC_16
//                              | UDMA_DST_INC_NONE
//                              | UDMA_ARB_4
//                              );
//
//    uDMAChannelTransferSet(UDMA_CH30_SW | UDMA_PRI_SELECT,
//                               UDMA_MODE_AUTO,
//                               (void *)audioBufferA,
//                               (void *)(SSI2_BASE + 0x008),
//                               4);
//
//    IntRegister(INT_UDMA, SSI2_DMA_Handler);
//    uDMAChannelEnable(UDMA_CH30_SW);


    uDMAChannelAssign(UDMA_CH13_SSI2TX);
//
//
    uDMAChannelAttributeDisable(UDMA_CH13_SSI2TX,
                               UDMA_ATTR_REQMASK);
//
    uDMAChannelAttributeEnable(UDMA_CH13_SSI2TX,
                               UDMA_ATTR_USEBURST
                               );
//                               UDMA_ATTR_REQMASK);
//
//
    uDMAChannelControlSet(UDMA_CH13_SSI2TX | UDMA_PRI_SELECT,
                          UDMA_SIZE_16 |
                          UDMA_SRC_INC_16 |
                          UDMA_DST_INC_NONE |
                          UDMA_ARB_2);
//
//
    uDMAChannelTransferSet(UDMA_CH13_SSI2TX | UDMA_PRI_SELECT,
                           UDMA_MODE_BASIC,
                           (void *)audioBufferA,
                           (void *)(SSI2_BASE + 0x008),
                           (AUDIO_BUFFER_SIZE/2));
//
//
    SSIIntRegister(SSI2_BASE, SSI2_DMA_Handler);
    SSIIntDisable(SSI2_BASE, SSI_TXEOT  |
                             SSI_TXFF   |
                             SSI_RXFF   |
//                             SSI_DMATX  |
                             SSI_DMARX  |
                             SSI_RXTO   |
                             SSI_RXOR
                                );
    SSIIntEnable(SSI2_BASE, SSI_DMATX);

    IntRegister(INT_SSI2, SSI2_DMA_Handler);
//
    SSIDMAEnable(SSI2_BASE, SSI_DMA_TX);
//    uDMAChannelEnable(UDMA_CH13_SSI2TX);
//    uDMAChannelDisable(UDMA_CH13_SSI2TX);

}



void UART_DMA_TransferA_Set(void){
    uDMAChannelTransferSet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT,
                           UDMA_MODE_AUTO,
                           (void *)(UART4_BASE + 0x000),
                           (void *)audioBufferA,
                           AUDIO_BUFFER_SIZE);
}


void UART_DMA_TransferB_Set(void){
    uDMAChannelTransferSet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT,
                           UDMA_MODE_AUTO,
                           (void *)(UART4_BASE + 0x000),
                           (void *)audioBufferB,
                           AUDIO_BUFFER_SIZE);
}

void SSI_DMA_TransferA_Set(void){
    uDMAChannelTransferSet(UDMA_CH13_SSI2TX | UDMA_PRI_SELECT,
                           UDMA_MODE_AUTO,
                           (void *)audioBufferA,
                           (void *)(SSI2_BASE + 0x008),
                           AUDIO_BUFFER_SIZE);
}


void SSI_DMA_TransferB_Set(void){
    uDMAChannelTransferSet(UDMA_CH13_SSI2TX | UDMA_PRI_SELECT,
                           UDMA_MODE_AUTO,
                           (void *)audioBufferB,
                           (void *)(SSI2_BASE + 0x008),
                           AUDIO_BUFFER_SIZE);
}


void UART_SSI_DMA_Init(){

        // UART Init
        //====================
        UART_Beaglebone_Init();

        UARTDisable(UART4_BASE);
        UARTFIFOEnable(UART4_BASE);
        UARTFIFOLevelSet(UART4_BASE, UART_FIFO_TX4_8, UART_FIFO_RX4_8); // half full fifo
        UARTEnable(UART4_BASE);
        //====================


        // Enable uDMA
        //====================
        SysCtlPeripheralEnable(SYSCTL_PERIPH_UDMA);
        while(!SysCtlPeripheralReady(SYSCTL_PERIPH_UDMA)) {

        }
        uDMAEnable();
        uDMAControlBaseSet(ucControlTable);
        //====================


        //====================

        // assign uart4 to ch18
        uDMAChannelAssign(UDMA_CH18_UART4RX);


        // Disable unnecessary attributes
        uDMAChannelAttributeDisable(UDMA_CH18_UART4RX,
    //                                UDMA_ATTR_ALTSELECT |
    //                                UDMA_ATTR_USEBURST |
    //                                UDMA_ATTR_HIGH_PRIORITY |
                                    UDMA_ATTR_REQMASK);
        uDMAChannelAttributeEnable(UDMA_CH18_UART4RX,
                                   UDMA_ATTR_USEBURST);



        uDMAChannelControlSet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT,
                              UDMA_SIZE_8 | UDMA_SRC_INC_NONE | UDMA_DST_INC_NONE | UDMA_ARB_1);

        uDMAChannelControlSet(UDMA_CH18_UART4RX | UDMA_ALT_SELECT,
                              UDMA_SIZE_8 | UDMA_SRC_INC_NONE | UDMA_DST_INC_NONE | UDMA_ARB_1);


        uDMAChannelTransferSet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT,
                               UDMA_MODE_PINGPONG,
                               (void *)(UART4_BASE + 0x000),
                               (void *)(SSI2_BASE + 0x008),
                               AUDIO_BUFFER_SIZE);


        uDMAChannelTransferSet(UDMA_CH18_UART4RX | UDMA_ALT_SELECT,
                               UDMA_MODE_PINGPONG,
                               (void *)(UART4_BASE + 0x000), // pain and suffering holy shit (UART4_DR_R goes to 0 when used like this)
                               (void *)(SSI2_BASE + 0x008),
                               AUDIO_BUFFER_SIZE);


        UARTIntRegister(UART4_BASE, UART_DMA_Handler);
        UARTIntEnable(UART4_BASE, UART_INT_DMARX);
        UARTDMAEnable(UART4_BASE, UART_DMA_RX);

        // Enable DMA channel
        uDMAChannelEnable(UDMA_CH18_UART4RX);

        SSIIntDisable(SSI2_BASE, SSI_TXEOT  |
                                 SSI_TXFF   |
                                 SSI_RXFF   |
                                 SSI_DMATX  |
                                 SSI_DMARX  |
                                 SSI_RXTO   |
                                 SSI_RXOR
                                    );
        IntDisable(INT_SSI2);

}




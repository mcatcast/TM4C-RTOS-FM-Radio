/*
 * beagle_spi.h
 *
 *  Created on: Nov 29, 2025
 *      Author: Maddie
 */

#ifndef MULTIMODDRIVERS_BEAGLE_SPI_H_
#define MULTIMODDRIVERS_BEAGLE_SPI_H_

#define AUDIO_BUFFER_SIZE 4
//
//extern volatile uint8_t audioBufferA[AUDIO_BUFFER_SIZE];
//extern volatile uint8_t audioBufferB[AUDIO_BUFFER_SIZE];
//extern volatile uint32_t audioReadIndex;

extern volatile uint8_t audioBufferA[AUDIO_BUFFER_SIZE];
extern volatile uint8_t audioBufferB[AUDIO_BUFFER_SIZE];

extern volatile uint8_t currentDMABuffer;
extern volatile bool bufferReady[2];

extern volatile bool ssiDMAActive;
extern volatile bool csAsserted;


void Beagle_UART_DMA_init(void);
void Beagle_SSI_DMA_Init(void);

extern void UART_DMA_Handler(void);
extern void SSI2_DMA_Handler(void);

void UART_DMA_TransferA_Set(void);
void UART_DMA_TransferB_Set(void);
void SSI_DMA_TransferA_Set(void);
void SSI_DMA_TransferB_Set(void);

void UART_SSI_DMA_Init();
#endif /* MULTIMODDRIVERS_BEAGLE_SPI_H_ */

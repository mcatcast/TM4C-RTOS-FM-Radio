/*
 * DisplayWrapper.h
 *
 *  Created on: Nov 5, 2025
 *      Author: Maddie
 */

#ifndef GRAPHICS_DISPLAYWRAPPER_H_
#define GRAPHICS_DISPLAYWRAPPER_H_

#include <MultimodDrivers/multimod_ST7789.h>


#define FRAME_BUFFER    128


void FB_ST7789_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void FB_ST7789_DrawVLine(uint16_t x, uint16_t y, uint16_t h, uint16_t color);
void FB_ST7789_DrawHLine(uint16_t x, uint16_t y, uint16_t w, uint16_t color);
void FB_ST7789_Fill(uint16_t color);
void FB_ST7789_DrawRectangle(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);

void FB_Flush(void);

#endif /* GRAPHICS_DISPLAYWRAPPER_H_ */

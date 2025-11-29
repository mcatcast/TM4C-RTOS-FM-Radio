/*
 * tftsdio.h
 *
 *  Created on: Sep 20, 2025
 *      Author: Maddie
 */

#ifndef GRAPHICS_TFTSDIO_H_
#define GRAPHICS_TFTSDIO_H_

#include <stdint.h>
#include <stdbool.h>

#include "console_def.h"



typedef struct {
    char ch;
    uint16_t color;
} CharCell;


typedef struct {
    CharCell chars[MAX_LINES][MAX_COLS];
    CharCell buffer[TFT_BUFFER_SIZE];
    uint16_t bg_color;
    uint16_t text_color;

    uint8_t cursor_x;
    uint8_t cursor_y;

    uint8_t x;
    uint8_t y;

    uint8_t columns; // buggy and not used
    uint8_t rows;

} Console;


void TFT_Console_Put_Char(Console* con, char c, uint16_t color);
void TFT_Console_Scroll(Console* con);
void TFT_Flush_Buffer(Console* con);
void TFT_Console_Init(Console* con, uint8_t x, uint8_t y, uint16_t text_color, uint16_t bg_color);
void TFT_Console_Clear(Console* con);
void TFTprintf(Console* con, const char* formated, ...);

#endif /* GRAPHICS_TFTSDIO_H_ */

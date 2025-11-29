/*
 * console_dim.h
 *
 *  Created on: Sep 21, 2025
 *      Author: Maddie
 */

#ifndef GRAPHICS_CONSOLE_DEF_H_
#define GRAPHICS_CONSOLE_DEF_H_

#define TFT_BUFFER_SIZE 128

#define MAX_LINES 8   // how many lines fit on screen
#define MAX_COLS 30    // characters per line
#define ASCII_NULL 0x00
#define ASCII_CLEAR '\f' //using form feed for clearing screen :p

#define PADDING 2

#define FONT_SIZE 1
#define SEQUENTIAL_CHAR_SPACE 6
#define CHAR_SIZE (SEQUENTIAL_CHAR_SPACE + (FONT_SIZE<<1) + (FONT_SIZE>>1) + (FONT_SIZE>>1))
#define NEW_LINE ((FONT_SIZE<<3) + 2)

#endif /* GRAPHICS_CONSOLE_DEF_H_ */

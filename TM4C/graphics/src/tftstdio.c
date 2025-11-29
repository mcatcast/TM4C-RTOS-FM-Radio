/*
 * tftstdio.c
 *
 *  Created on: Sep 20, 2025
 *      Author: Maddie
 */

#include <stdbool.h>
#include <stdarg.h>

#include <MultimodDrivers/multimod_ST7789.h>

#include "../tftsdio.h"
#include "../SPI_string.h"
#include "../utils/ustdlib.h"
#include "../console_def.h"


/*******************************Private Functions***********************************/


void TFT_Console_Put_Char(Console* con, char c, uint16_t color){

    for (uint8_t i = 0; i < TFT_BUFFER_SIZE; i++) {
        if (con->buffer[i].ch == ASCII_NULL) {
            con->buffer[i].ch = c;
            con->buffer[i].color = color;
            return;
        }
    }

    // buffer full
    TFT_Flush_Buffer(con);
    con->buffer[0].ch = c;
    con->buffer[0].color = color;

}



void TFT_Console_Scroll(Console* con){

    CharCell cell;
    CharCell cell_next_row;

    uint8_t draw_x = 0;
    uint8_t draw_y = 0;

    // move each char up one row
    for(int x = 0; x < MAX_COLS; x++){
        // only iterate until second to last line
        for(int y = 0; y<MAX_LINES-1; y++){

            draw_x = con->x + (x * CHAR_SIZE);
            draw_y = con->y + (y * NEW_LINE);

            cell = con->chars[y][x];
            cell_next_row = con->chars[y+1][x];

            // if the next one is the same no need to redraw
            if(cell.ch != cell_next_row.ch){
                // draw over the old char "erase"
                ST7789_DrawCharStatic(cell.ch, con->bg_color, draw_x, draw_y);

                if(cell_next_row.ch != ASCII_NULL){
                    // if the next char is not NULL then draw it
                    ST7789_DrawCharStatic(cell_next_row.ch, cell_next_row.color, draw_x, draw_y);
                }
            }

            con->chars[y][x].ch = cell_next_row.ch;
            con->chars[y][x].color = cell_next_row.color;
        }
    }

    // clear last row
    for(int x = 0; x < MAX_COLS; x++){
        draw_x = con->x + (x * CHAR_SIZE);
        draw_y = con->y + ((MAX_LINES-1) * NEW_LINE);

        ST7789_DrawCharStatic(con->chars[MAX_LINES-1][x].ch , con->bg_color, draw_x, draw_y);

        con->chars[MAX_LINES-1][x].ch = ASCII_NULL;
    }

    // reset cursor to last line
    con->cursor_x = 0;
    con->cursor_y = (MAX_LINES-1);

}
/*******************************Private Functions***********************************/

void TFT_Flush_Buffer(Console* con){

    for(uint8_t buffer_index = 0; buffer_index < TFT_BUFFER_SIZE; buffer_index++){

        char c = con->buffer[buffer_index].ch;
        uint16_t color = con->buffer[buffer_index].color;

        if(c == ASCII_NULL){
            break;
        }

        if(c == ASCII_CLEAR){
            TFT_Console_Clear(con);
            con->buffer[buffer_index].ch = ASCII_NULL;
            continue;
        }

        // new line or carriage return :p
        if(c == '\n' || c == '\r'){
            con->cursor_y++;
            con->cursor_x = 0;
            if(con->cursor_y > MAX_LINES-1){
                TFT_Console_Scroll(con);
                con->cursor_y = MAX_LINES-1;
            }

            con->buffer[buffer_index].ch = ASCII_NULL;

            continue;
        }


        // handle out of bounds
        if(con->cursor_x > MAX_COLS - 1){
            con->cursor_y++;
            con->cursor_x = 0;
            if(con->cursor_y > MAX_LINES-1){
                TFT_Console_Scroll(con);
                con->cursor_y = MAX_LINES-1;
            }
        }


        uint8_t draw_x = con->x + (con->cursor_x * CHAR_SIZE);
        uint8_t draw_y = con->y + ((con->cursor_y)* NEW_LINE);

        // set character into console char array
        con->chars[con->cursor_y][con->cursor_x].ch = c;
        con->chars[con->cursor_y][con->cursor_x].color = color;

        ST7789_DrawCharStatic(c, color, draw_x, draw_y);

        con->cursor_x++;

        // clear buffer while iterating through it
        // prep for next buffer fill
        con->buffer[buffer_index].ch = ASCII_NULL;
    }
}

void TFT_Console_Clear(Console* con) {
    // Reset all character cells
    uint8_t draw_x = 0;
    uint8_t draw_y = 0;

    for(int x = 0; x < MAX_COLS; x++){
        for(int y = 0; y<MAX_LINES; y++){
            draw_x = con->x + (x * CHAR_SIZE);
            draw_y = con->y + (y * NEW_LINE);

            char c = con->chars[y][x].ch;

            if(c != ASCII_NULL){
                ST7789_DrawCharStatic(c, con->bg_color, draw_x, draw_y);
                con->chars[y][x].ch = ASCII_NULL;
            }
        }
    }
    con->cursor_x = 0;
    con->cursor_y = 0;
}



void TFT_Console_Init(Console* con, uint8_t x, uint8_t y, uint16_t text_color, uint16_t bg_color){
    con->bg_color = bg_color;
    con->x = x;
    con->y = y;
    con->columns = MAX_COLS;
    con->rows = MAX_LINES;
    con->text_color = text_color;


    con->cursor_x = 0;
    con->cursor_y = 0;

    for(uint8_t row = 0; row < MAX_LINES; row++){
        for(uint8_t col = 0; col < MAX_COLS; col++){
            con->chars[row][col].ch = ASCII_NULL;
            con->chars[row][col].color = bg_color;
        }
    }
    for(uint8_t i = 0; i < TFT_BUFFER_SIZE; i++){
        con->buffer[i].ch = ASCII_NULL;
    }


    // for 'painting' the background area
    // buggy
//    for(uint8_t i = 0-PADDING; i < CHAR_SIZE*MAX_COLS + PADDING; i++){
//        for(uint8_t j = 0-PADDING; j < NEW_LINE*MAX_LINES+PADDING; j++){
//            ST7789_DrawPixel(x+i, y+j, bg_color);
//        }
//    }

}


void TFTprintf(Console* con, const char* formated, ...) {

    // use half of the print buffer ¯\_(ツ)_/¯
    // could probably be less
    char buffer[TFT_BUFFER_SIZE>>1];
    va_list args;

    va_start(args, formated);

    int length = uvsnprintf(buffer, sizeof(buffer), formated, args);

    va_end(args);

    if (length <= 0){
        return;
    }else{
        for (int i = 0; i < length && i < sizeof(buffer); i++) {
            TFT_Console_Put_Char(con, buffer[i], con->text_color);
        }
    }

//    TFT_Flush_Buffer(con);
}







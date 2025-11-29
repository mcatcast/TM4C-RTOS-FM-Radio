/*
 * sine_table.h
 *
 *  Created on: Nov 29, 2025
 *      Author: Maddie
 */

#ifndef SINE_TABLE_H_
#define SINE_TABLE_H_

#include <stdint.h>
#define SINE_TABLE_SIZE 256
#define TABLE_SCALE 32768

extern const int16_t sine_table[SINE_TABLE_SIZE];

#endif /* SINE_TABLE_H_ */

/*
 * lp_filter.h
 *
 *  Created on: May 8, 2025
 *      Author: juy13
 */

#ifndef INC_LP_FILTER_H_
#define INC_LP_FILTER_H_
#define size 10

#include "stdint.h"



typedef struct {
	uint8_t current_index;
	int16_t past_x_values[size];
	int16_t past_y_values[size];
	int16_t past_z_values[size];
	uint16_t coefficients[size]; // Potential use later
} filter_t;

typedef struct {
	int16_t avg_x;
	int16_t avg_y;
	int16_t avg_z;
} avg_t;

void filter_init(void);
avg_t filter_task(int16_t x, int16_t y, int16_t z);


#endif /* INC_LP_FILTER_H_ */

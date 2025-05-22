/*
 * lp_filter.c
 *
 *  Created on: May 8, 2025
 *      Author: juy13
 */

// System includes
#include "stdio.h"

// Private includes
#include "lp_filter.h"

// Calibration Corrections for IMU
#define X_CORRECTION -95
#define Y_CORRECTION -220
#define Z_CORRECTION 112
#define SCALE_FACTOR 0.99

/* Program */

// Required filter variables
static filter_t filter;
static avg_t averages;
static uint16_t sample_count = 0;

// Initialises the filter with 0 values for each array
void filter_init(void)
{
	filter.current_index = 0;
	for (int i = 0; i < BUFF_SIZE; i++) {
	    filter.past_x_values[i] = 0;
	    filter.past_y_values[i] = 0;
	    filter.past_z_values[i] = 0;
	}
	averages.avg_x = 0;
	averages.avg_y = 0;
	averages.avg_z = 0;
}

// Filters input IMU data using a moving average array
avg_t filter_task(int16_t x, int16_t y, int16_t z)
{
    filter.past_x_values[filter.current_index] = (x - X_CORRECTION) * SCALE_FACTOR;
    filter.past_y_values[filter.current_index] = (y - Y_CORRECTION) * SCALE_FACTOR;
    filter.past_z_values[filter.current_index] = (z - Z_CORRECTION) * SCALE_FACTOR;
    if (sample_count < BUFF_SIZE) {
       	sample_count++;
    }
    filter.current_index += 1;
    if (filter.current_index >= sample_count) {
    	filter.current_index = 0;
    }
    int32_t sum_x = 0, sum_y = 0, sum_z = 0;
    for (int i = 0; i < sample_count; i++) {
        sum_x += filter.past_x_values[i];
        sum_y += filter.past_y_values[i];
        sum_z += filter.past_z_values[i];
    }
    averages.avg_x = sum_x / sample_count;
    averages.avg_y = sum_y / sample_count;
    averages.avg_z = sum_z / sample_count;

    return averages;
}

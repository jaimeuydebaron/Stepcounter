/*
 * lp_filter.c
 *
 *  Created on: May 8, 2025
 *      Author: juy13
 */


#include "lp_filter.h"
#include "stdio.h"
#include "stdint.h"


static filter_t filter;
static avg_t averages;
static uint16_t sample_count = 0;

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

avg_t filter_task(int16_t x, int16_t y, int16_t z)
{
    filter.past_x_values[filter.current_index] = x;
    filter.past_y_values[filter.current_index] = y;
    filter.past_z_values[filter.current_index] = z;

    filter.current_index += 1;
    if (filter.current_index >= BUFF_SIZE) {
    	filter.current_index = 0;
    }

    int16_t sum_x = 0, sum_y = 0, sum_z = 0;

//    for (int i = 0; i < BUFF_SIZE; i++) {
//        sum_x += filter.past_x_values[i];
//        sum_y += filter.past_y_values[i];
//        sum_z += filter.past_z_values[i];
//    }

    averages.avg_x = sum_x / BUFF_SIZE;
    averages.avg_y = sum_y / BUFF_SIZE;
    averages.avg_z = sum_z / BUFF_SIZE;

    return averages;
}



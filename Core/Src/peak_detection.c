/*
 * peak_detection.c
 *
 *  Created on: May 12, 2025
 *      Author: juy13
 */


#include "peak_detection.h"
#include "stdint.h"
#include "stdio.h"

#define ACCELERATION_THRESHOLD 290000000
#define SAMPLE_COOLDOWN 35

static int steps = 0;
static int sample_count = SAMPLE_COOLDOWN;


int32_t acceleration_magnitude(int16_t x, int16_t y, int16_t z)
{
    return (int32_t)x * x + (int32_t)y * y + (int32_t)z * z;
}

int8_t detect_peak(int16_t x, int16_t y, int16_t z)
{

	if (acceleration_magnitude(x, y, z) > ACCELERATION_THRESHOLD && sample_count > SAMPLE_COOLDOWN)
	{
		steps++;
		sample_count = 0;
	}
	sample_count++;

	return steps;


}

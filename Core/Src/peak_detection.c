/*
 * peak_detection.c
 *
 *  Created on: May 12, 2025
 *      Author: juy13
 */


#include "peak_detection.h"


#define ACCELERATION_THRESHOLD 290000000
#define SAMPLE_COOLDOWN 14

static int sample_count = SAMPLE_COOLDOWN;
static int32_t acceleration;


int32_t acceleration_magnitude(int16_t x, int16_t y, int16_t z)
{
    return (int32_t)x * x + (int32_t)y * y + (int32_t)z * z;
}

bool detect_peak(int16_t x, int16_t y, int16_t z)
{

	acceleration = acceleration_magnitude(x, y, z);
	if (acceleration > ACCELERATION_THRESHOLD && sample_count > SAMPLE_COOLDOWN)
	{
		sample_count = 0;
		return true;
	}
	sample_count++;

	return false;
}

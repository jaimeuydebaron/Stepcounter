/*
 * peak_detection.c
 *
 *  Created on: May 12, 2025
 *      Author: juy13
 */


#include "peak_detection.h"
#include "stdint.h"
#include "stdio.h"
#define ACCELERATION_THRESHOLD 500000
#define ACCEL_ZERO 8000000
static int steps = 0;
static int samples = 100;


int32_t acceleration_magnitude(int16_t x, int16_t y, int16_t z)
{
    return (int32_t)x * x + (int32_t)y * y + (int32_t)z * z;
}

int8_t detect_peak(int16_t x, int16_t y, int16_t z)
{

//	if ((acceleration_magnitude(x, y, z) - ACCEL_ZERO) > ACCELERATION_THRESHOLD && samples > 100)
//	{
//		steps++;
//		samples = 0;
//	}
	samples ++;

	return steps;


}

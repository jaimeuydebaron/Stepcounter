/*
 * peak_detection.c
 *
 *  Created on: May 12, 2025
 *      Author: juy13
 */


#include "peak_detection.h"
#include <stdio.h>
#include "usart.h"
#include "task_buttons.h"


#define ACCELERATION_UPPER_THRESHOLD 290000000
#define ACCELERATION_LOWER_THRESHOLD 250000000
#define STEP_MIN_PERIOD 50
#define STEP_MAX_PERIOD 150


static int step_ticks = 0;
static uint32_t acceleration;
static bool peak_detected;

uint32_t acceleration_magnitude(int16_t x, int16_t y, int16_t z)
{
    return (int32_t)x * x + (int32_t)y * y + (int32_t)z * z;
}

bool detect_peak(int16_t x, int16_t y, int16_t z)
{

	acceleration = acceleration_magnitude(x, y, z);

	if (acceleration > ACCELERATION_UPPER_THRESHOLD && !peak_detected) {
		peak_detected = true;
		step_ticks = 0;
	}

	if (peak_detected) {

		if (acceleration < ACCELERATION_LOWER_THRESHOLD && step_ticks > STEP_MIN_PERIOD) {
			    peak_detected = false;
				step_ticks = 0;
				return true;
			}

		if (step_ticks > STEP_MAX_PERIOD) {
			peak_detected = false;
			step_ticks = 0;
			return false;
		}

		step_ticks++;

	}

	if (get_usart_toggle()) {
		char x_buffer[16] = {0};
		snprintf(x_buffer, sizeof(x_buffer), "M:%ld\r\n", acceleration);
		HAL_UART_Transmit(&huart2, (const uint8_t  *)x_buffer, sizeof(x_buffer), 1000);
	}

	return false;
}

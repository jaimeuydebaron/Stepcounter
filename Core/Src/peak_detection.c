/*
 * peak_detection.c
 *
 *  Created on: May 12, 2025
 *      Author: juy13
 */

// System includes
#include "stdio.h"

// Private includes
#include "peak_detection.h"
#include "task_buttons.h"

// HAL Layer includes
#include "usart.h"

/* Program */

// Acceleration calculation definitions
#define ACCELERATION_UPPER_THRESHOLD 290000000
#define ACCELERATION_LOWER_THRESHOLD 250000000
#define STEP_MIN_PERIOD 50
#define STEP_MAX_PERIOD 150

// Required peak detection variables
static int step_ticks = 0;
static uint32_t acceleration;
static bool peak_detected;

// Calculates magnitude of acceleration using x^2 + y^2 + z^2
uint32_t acceleration_magnitude(int16_t x, int16_t y, int16_t z)
{
    return (int32_t)x * x + (int32_t)y * y + (int32_t)z * z;
}

// Step detection using step period calculation - registers the full step waveform against a period acceptable step period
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

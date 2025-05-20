/*
 * task_blinky.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */

// HAL layer includes
#include "gpio.h"
#include "app.h"
#include "rgb.h"
#include "pwm.h"

// Percentage value scaler
#define PERCENT_SCALE 100

/* Program */

// Turns on LD1 when in testing mode
void testing_lights(void)
{
	system_info_t system_info = get_system_info();
	if (system_info.current_state == STATE_TESTING) {
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
	} else {
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
	}
}

// Changes DS1-DS4 depending on the percentage of our goal
void goal_progress_lights(void)
{
	system_info_t system_info = get_system_info();
	uint8_t percentage = (system_info.steps * PERCENT_SCALE) / system_info.saved_goal;
	if (percentage < 25) {
		pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, percentage * 4);
	}
	if (percentage >= 50) {
		rgb_led_on(RGB_RIGHT);
	} else {
		rgb_led_off(RGB_RIGHT);
	}
	if (percentage >= 75) {
		rgb_led_on(RGB_DOWN);
	} else {
		rgb_led_off(RGB_DOWN);
	}
	if (percentage >= 100) {
		rgb_led_on(RGB_LEFT);
	} else {
		rgb_led_off(RGB_LEFT);
	}
}

// Main lights task handler
void blinky_task_execute(void)
{
	testing_lights();
	goal_progress_lights();
}

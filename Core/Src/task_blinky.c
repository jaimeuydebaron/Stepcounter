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
#define LED_SCALER 4

// Percentage value definitions
#define TWENT_FIVE_PERCENT 25
#define FIFTY_PERCENT 50
#define SEVENTY_FIVE_PERCENT 75
#define FULL_PERCENT 100

/* Program */

// Turns on LD1 when in testing mode
void testing_lights(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	if (system_info_states.current_state == STATE_TESTING) {
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
	} else {
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
	}
}

// Changes DS1-DS4 depending on the percentage of our goal
void goal_progress_lights(void)
{
	system_info_steps_t system_info_steps = get_system_info_steps();
	system_info_goal_t system_info_goal = get_system_info_goal();
	uint8_t percentage = (system_info_steps.steps * PERCENT_SCALE) / system_info_goal.saved_goal;
	if (percentage < TWENT_FIVE_PERCENT) {
		pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, percentage * LED_SCALER);
	} else {
		pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, FULL_PERCENT);
	}
	if (percentage >= FIFTY_PERCENT) {
		rgb_led_on(RGB_RIGHT);
	} else {
		rgb_led_off(RGB_RIGHT);
	}
	if (percentage >= SEVENTY_FIVE_PERCENT) {
		rgb_led_on(RGB_DOWN);
	} else {
		rgb_led_off(RGB_DOWN);
	}
	if (percentage >= FULL_PERCENT) {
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

/*
 * task_buttons.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */
#include "rgb.h"
#include "buttons.h"
#include "stdbool.h"
#include "task_pwm.h"
#include "app.h"

#include "main.h"

/* Program */
#define TEST_STEP_INCREMENT 80
#define DOUBLE_TAP_THRESHOLD 67
#define JOYSTICK_HOLD_THRESHOLD 500

static int double_tap_count = 135;
static system_info_t system_info;
static uint16_t start_tick = 0;
static uint16_t stop_tick = 0;
static bool just_switched_goal = false;

void switch_to_testing(void)
{
	if 	(double_tap_count <= DOUBLE_TAP_THRESHOLD) {
		if (system_info.current_state != STATE_TESTING) {
			system_info.prev_state = system_info.current_state;
			system_info.current_state = STATE_TESTING;
		} else {
			system_info.current_state = system_info.prev_state;
		}
	}
	double_tap_count = 0;
}

void switch_to_goal_setting(void)
{
	if (system_info.display_state == STATE_GOAL_PROGRESS) {
		switch (buttons_checkButton(JOYSTICK)) {
			case PUSHED:
				start_tick = HAL_GetTick();
			break;
			case RELEASED:
				stop_tick = HAL_GetTick();
			break;
			case NO_CHANGE:

			break;

			default:

			break;
		}
		if (stop_tick - start_tick >= JOYSTICK_HOLD_THRESHOLD) {
			just_switched_goal = !just_switched_goal;
			stop_tick = 0;
			start_tick = 0;
		}
		if (just_switched_goal) {
			system_info.goal_state = GOAL_SET;

		} else {
			system_info.goal_state = GOAL_NORMAL;
		}
	}
//	} else if ((system_info.display_state == STATE_CURRENT_STEPS) || (system_info.display_state == STATE_DISTANCE_TRAVELLED)) {
//		switch (buttons_checkButton(JOYSTICK)) {
//			case PUSHED:
//				system_info.goal_state = GOAL_NORMAL;
//			break;
//			case RELEASED:
//				system_info.goal_state = GOAL_NORMAL;
//			break;
//			case NO_CHANGE:
//				system_info.goal_state = GOAL_NORMAL;
//
//			break;
//
//			default:
//
//			break;
//		}
//	}
}

void check_buttons(void)
{
	if (buttons_checkButton(UP) == PUSHED) {
		pwm_task();
		system_info.steps += TEST_STEP_INCREMENT; // Add 80 steps every time button up is pressed
	}
	if (buttons_checkButton(DOWN) == PUSHED) {
		rgb_led_toggle(RGB_DOWN);
		switch_to_testing();
	}
	if (buttons_checkButton(RIGHT) == PUSHED) {
		rgb_led_toggle(RGB_RIGHT);
	}
	if (buttons_checkButton(LEFT) == PUSHED) {
		rgb_led_toggle(RGB_LEFT);
	}
}

system_info_t button_task_execute(void)
{
	buttons_update();
	system_info = get_system_info();
	rgb_colour_all_on();
	double_tap_count++;
	check_buttons();
	switch_to_goal_setting();
	return system_info;
}

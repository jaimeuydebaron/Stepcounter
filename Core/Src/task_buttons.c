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
#include "state_machine.h"
#include "main.h"

/* Program */
static int count = 135;
static bool transmit_enable = true;
static system_info_t system_info;
static uint16_t start_tick = 0;
static uint16_t stop_tick = 0;
static bool just_switched_goal = false;


system_info_t button_task_execute(void) /* Program to toggle DS1-DS4 when SW1-SW4 is pressed */
{
	buttons_update(); // Button polling
	system_info = get_system_info();
	rgb_colour_all_on();
	count ++;

	if (buttons_checkButton(UP) == PUSHED) {
		pwm_task();
		system_info.steps += 80; // Add 80 steps everytime button up is pressed
	}
	if (buttons_checkButton(DOWN) == PUSHED) {
		rgb_led_toggle(RGB_DOWN);

		if 	(count <= 67)
		{
			if (system_info.current_state != STATE_TESTING) {
				system_info.prev_state = system_info.current_state;
				system_info.current_state = STATE_TESTING;
			} else {
				system_info.current_state = system_info.prev_state;
			}
		}
		count = 0;
	}
	if (buttons_checkButton(RIGHT) == PUSHED) {
		rgb_led_toggle(RGB_RIGHT);
	}
	if (buttons_checkButton(LEFT) == PUSHED) {
		rgb_led_toggle(RGB_LEFT);
	}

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
		}
		if (stop_tick - start_tick >= 67) {
			just_switched_goal = !just_switched_goal;
			stop_tick = 1;
			start_tick = 0;
		}
		if (just_switched_goal) {
			system_info.goal_state = GOAL_SET;

		} else {
			system_info.goal_state = GOAL_NORMAL;
		}
	} else if ((system_info.display_state == STATE_CURRENT_STEPS) || (system_info.display_state == STATE_DISTANCE_TRAVELLED)) {
		switch (buttons_checkButton(JOYSTICK)) {
			case PUSHED:
				system_info.goal_state = GOAL_NORMAL;
			break;
			case RELEASED:
				system_info.goal_state = GOAL_NORMAL;
			break;
			case NO_CHANGE:
				system_info.goal_state = GOAL_NORMAL;

			break;
		}
	}


	return system_info;


}

bool transmit(void)
{
	return transmit_enable;
}



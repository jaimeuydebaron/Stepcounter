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
#define STEP_INCREMENT 80
#define DOUBLE_TAP_THRESHOLD 67


static uint8_t double_tap_count = 135;
static bool just_switched_to_testing = false;

static uint32_t just_switched_tick = 0;
static main_state_t prev_main_state;
static main_state_t current_main_state;

static uint32_t steps;

void switch_to_testing(void)
{
	system_info_t system_info = get_system_info();
	if 	(double_tap_count <= DOUBLE_TAP_THRESHOLD) {
		if ((system_info.current_state != STATE_TESTING) && (just_switched_to_testing == false)) {
			prev_main_state = system_info.current_state;
			current_main_state = STATE_TESTING;
			set_system_info_current_state(current_main_state);
			just_switched_to_testing = true;
			just_switched_tick = HAL_GetTick();
		} else if ((system_info.current_state == STATE_TESTING) && (just_switched_to_testing == false)){
			current_main_state = prev_main_state;
			set_system_info_current_state(current_main_state);
			just_switched_to_testing = true;
			just_switched_tick = HAL_GetTick();
		}
	}
	double_tap_count = 0;
	if (HAL_GetTick() - just_switched_tick > 500) {
		just_switched_to_testing = false;
	}
}



void check_buttons(void)
{
	if (buttons_checkButton(UP) == PUSHED) {
		pwm_task();
		steps += STEP_INCREMENT;
		set_system_info_steps(steps); // Add 80 steps every time button up is pressed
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

void button_task_execute(void)
{
	buttons_update();
	rgb_colour_all_on();
	double_tap_count++;
	check_buttons();

}


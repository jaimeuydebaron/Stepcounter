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

/* Program */
static int count = 135;
//static int joystick_count = 135;
static bool transmit_enable = true;
static system_info_t system_info;

system_info_t button_task_execute(void) /* Program to toggle DS1-DS4 when SW1-SW4 is pressed */
{
	buttons_update(); // Button polling
	system_info = get_system_info();
	rgb_colour_all_on();
	count ++;


	if (buttons_checkButton(UP) == PUSHED)
	{
		pwm_task();
		system_info.steps += 80;
	}


	if (buttons_checkButton(DOWN) == PUSHED)
	{
		rgb_led_toggle(RGB_DOWN);
		transmit_enable = !transmit_enable;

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

	if (buttons_checkButton(RIGHT) == PUSHED)
	{
		rgb_led_toggle(RGB_RIGHT);
	}
	if (buttons_checkButton(LEFT) == PUSHED)
	{
		rgb_led_toggle(RGB_LEFT);
	}
	if (buttons_checkButton(JOYSTICK) == PUSHED)
	{

	}

	return system_info;


}

bool transmit(void)
{
	return transmit_enable;
}



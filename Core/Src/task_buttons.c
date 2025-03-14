/*
 * task_buttons.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */
#include "rgb.h"
#include "buttons.h"
#include "tim.h"
#include "stdbool.h"
#include "pwm.h"
#include "task_pwm.h"

/* Program */
static bool transmit_enable = true;

bool button_task_execute(bool transmit_enable) /* Program to toggle DS1-DS4 when SW1-SW4 is pressed */
{
	buttons_update(); // Button polling
	rgb_colour_all_on();

	if (buttons_checkButton(UP) == PUSHED)
	{
		pwm_task();
	}
	if (buttons_checkButton(DOWN) == PUSHED)
	{
		rgb_led_toggle(RGB_DOWN);
		transmit_enable = !transmit_enable;
	}
	if (buttons_checkButton(RIGHT) == PUSHED)
	{
		rgb_led_toggle(RGB_RIGHT);
	}
	if (buttons_checkButton(LEFT) == PUSHED)
	{
		rgb_led_toggle(RGB_LEFT);
	}

	return transmit_enable;
}


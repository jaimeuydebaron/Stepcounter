/*
 * task_buttons.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

#include "rgb.h"
#include "buttons.h"

void button_task_execute(void)
{
	buttons_update(); // Button polling
	rgb_colour_all_on();

	if (buttons_checkButton(UP) == PUSHED)
	{
		rgb_led_toggle(RGB_UP);
	}
	if (buttons_checkButton(DOWN) == PUSHED)
	{
		rgb_led_toggle(RGB_DOWN);
	}
	if (buttons_checkButton(RIGHT) == PUSHED)
	{
		rgb_led_toggle(RGB_RIGHT);
	}
	if (buttons_checkButton(LEFT) == PUSHED)
	{
		rgb_led_toggle(RGB_LEFT);
	}
}

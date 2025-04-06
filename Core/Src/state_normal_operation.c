/*
 * state_normal_operation.c
 *
 *  Created on: Apr 6, 2025
 *      Author: juy13
 */

/*Include statements*/
#include "buttons.h"
#include "state_machine.h"
#include "stdbool.h"
#include "tim.h"

static step_info_t step_info;
static uint8_t switch_two_pressed_delay = 134;
static uint8_t sw_two_count_normal_opp = 0;

void increment_step(void)
{
	if (buttons_checkButton(UP) == PUSHED)
	{
		step_info.count += 80;
	}
}

void switch_state_to_testing(void)
{
	if (buttons_checkButton(DOWN) == PUSHED)
	{
		sw_two_count_normal_opp = 0;
		if (buttons_checkButton(DOWN) == PUSHED)
		{
			current_main_state = STATE_TESTING;
		}
		if 	(sw_two_count_normal_opp >= 134)
		{
			sw_two_count_normal_opp = 0;
		}
		sw_two_count_normal_opp++;
	}
}

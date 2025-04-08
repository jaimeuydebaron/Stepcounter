/*
 * state_testing.c
 *
 *  Created on: Apr 6, 2025
 *      Author: juy13
 */

/*Include statements*/
//#include "buttons.h"
//#include "state_machine.h"
//#include "task_joystick.h"
//#include "state_normal_operation.h"
//
//static uint8_t sw_two_count_testing = 0;
//static uint32_t increment_interval = step_info.goal / 15;
//
//void change_step_count(joystick_info_t joystick)
//{
//	if ((joystick.y_percentage > 0 ) && (joystick.y_direction == "Up   "))
//	{
//		HAL_Delay(1000);
//		step_info.count += increment_interval;
//		if (step_info.count > step_info.goal)
//		{
//			step_info.count = step_info.goal;
//		}
//	}
//	if ((joystick.y_percentage > 0 ) && (joystick.y_direction == "Down "))
//	{
//		HAL_Delay(1000);
//		step_info.count -= increment_interval;
//		if (step_info.count <= 0)
//		{
//			step_info.count = 0;
//		}
//	}
//}
//
//void switch_state_to_normal(void)
//{
//	if (buttons_checkButton(DOWN) == PUSHED)
//	{
//		sw_two_count_testing = 0;
//		if (buttons_checkButton(DOWN) == PUSHED)
//		{
//			current_main_state = STATE_NORMAL_OPERATION;
//		}
//		if 	(sw_two_count_testing >= 134)
//		{
//			sw_two_count_testing = 0;
//		}
//		sw_two_count_testing++;
//	}
//}

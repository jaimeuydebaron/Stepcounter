/*
 * task_joystick.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */
#include "stdint.h"
#include "gpio.h"
#include "adc.h"
#include "task_joystick.h"
#include "stdio.h"
#include "string.h"
#include "app.h"
#include "state_machine.h"
#include "stdbool.h"

/* Program */
#define TOLERANCE 200
#define RIGHT_MAX 485
#define LEFT_MAX 4095
#define UP_MAX 340
#define DOWN_MAX 4095
#define PERCENT_SCALER 100
#define PERCENT_RESET 0

static uint16_t raw_adc[3];
static joystick_info_t joystick;
static system_info_t system_info;
//static int count = 0;
static bool just_switched_screen = false;
static bool just_switched_unit = false;
static uint16_t potentiometer;

void joystick_set_pos(void) /* Program to set the position of the joystick into a struct at all times */
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
	potentiometer = raw_adc[0];
	joystick.y_pos = raw_adc[2];
	joystick.x_pos = raw_adc[1];
} /* for push */

void joystick_set_direction(void) /* Program that finds the direction of joystick displacement */
{
	joystick.x_centre = 2280;
	joystick.y_centre = 2290;

	if (joystick.x_pos < (joystick.x_centre - TOLERANCE)) {
		strcpy(joystick.x_direction, "Right");
	} else if (joystick.x_pos > (joystick.x_centre + TOLERANCE)) {
		strcpy(joystick.x_direction, "Left ");
	} else {
		strcpy(joystick.x_direction, "Rest ");
	}

	if (joystick.y_pos < (joystick.y_centre - TOLERANCE)) {
		strcpy(joystick.y_direction, "Up   ");
	} else if (joystick.y_pos > (joystick.y_centre + TOLERANCE)) {
		strcpy(joystick.y_direction, "Down ");
	} else {
		strcpy(joystick.y_direction, "Rest ");
	}
}

void joystick_set_percentage(void) /* Program that finds the percentage of joystick displacement */
{
	uint16_t space_left = LEFT_MAX - joystick.x_centre;
	uint16_t space_right = joystick.x_centre - RIGHT_MAX;
	joystick.x_percentage = PERCENT_RESET;

	if (joystick.x_pos < (joystick.x_centre - TOLERANCE))
	{
		joystick.x_percentage = PERCENT_SCALER * (joystick.x_centre - joystick.x_pos) / space_right;

	}
	else if (joystick.x_pos > (joystick.x_centre + TOLERANCE))
	{
		joystick.x_percentage = PERCENT_SCALER * (joystick.x_pos - joystick.x_centre) / space_left;
	}

	uint16_t space_up = joystick.y_centre - UP_MAX;
	uint16_t space_down = DOWN_MAX - joystick.y_centre;
	joystick.y_percentage = PERCENT_RESET;


	if (joystick.y_pos < (joystick.y_centre - TOLERANCE))
	{

		joystick.y_percentage = PERCENT_SCALER * (joystick.y_centre - joystick.y_pos) / space_up;

		if ((system_info.current_state == STATE_TESTING) && (system_info.steps < system_info.goal)) {
			system_info.steps += joystick.y_percentage * 0.05;
			if (system_info.steps >= system_info.goal) {
				system_info.steps = system_info.goal;
			}
		}

	}
	else if (joystick.y_pos > (joystick.y_centre + TOLERANCE))
	{

		joystick.y_percentage = PERCENT_SCALER * (joystick.y_pos - joystick.y_centre) / space_down;

		if ((system_info.current_state == STATE_TESTING) && (system_info.steps > 0)) {
			system_info.steps -= joystick.y_percentage * 0.05;
			if (system_info.steps <= 0) {
				system_info.steps = 0;
			}
		}
	}

	if (joystick.x_percentage >= 75)
	{
		if ((joystick.x_pos < (joystick.x_centre - TOLERANCE)) && (just_switched_screen == false)){
			if (system_info.display_state == STATE_CURRENT_STEPS) {
				system_info.display_state = STATE_GOAL_PROGRESS;
				system_info.goal_state = GOAL_NORMAL;
				just_switched_screen = true;
			} else if ((system_info.display_state == STATE_GOAL_PROGRESS) && (system_info.goal_state == GOAL_NORMAL)){
				system_info.display_state = STATE_DISTANCE_TRAVELLED;
				just_switched_screen = true;
			} else if (system_info.display_state == STATE_DISTANCE_TRAVELLED) {
				system_info.display_state = STATE_CURRENT_STEPS;
				just_switched_screen = true;
			}
		} else if (joystick.x_pos > (joystick.x_centre + TOLERANCE) && (just_switched_screen == false)){
			if (system_info.display_state == STATE_CURRENT_STEPS) {
				system_info.display_state = STATE_DISTANCE_TRAVELLED;
				just_switched_screen = true;
			} else if (system_info.display_state == STATE_DISTANCE_TRAVELLED) {
				system_info.display_state = STATE_GOAL_PROGRESS;
				system_info.goal_state = GOAL_NORMAL;
				just_switched_screen = true;
			} else if ((system_info.display_state == STATE_GOAL_PROGRESS) && (system_info.goal_state == GOAL_NORMAL)) {
				system_info.display_state = STATE_CURRENT_STEPS;
				just_switched_screen = true;
			}
		}


	}

	if (joystick.y_percentage >= 80)
	{
//		joystick.y_percentage = 100;
		if ((joystick.y_pos < (joystick.y_centre - TOLERANCE)) && (just_switched_unit == false)) {
			if (system_info.display_state == STATE_CURRENT_STEPS) {
				if (system_info.step_goal_units == STEPS) {
					system_info.step_goal_units = GOAL;
					just_switched_unit = true;
				} else {
					system_info.step_goal_units = STEPS;
					just_switched_unit = true;
				}
			}
			if (system_info.display_state == STATE_DISTANCE_TRAVELLED) {
				if (system_info.dist_units == KM) {
					system_info.dist_units = YD;
					just_switched_unit = true;
				} else {
					system_info.dist_units = KM;
					just_switched_unit = true;
				}
			}
		}
	}


	if (joystick.x_percentage == 0) {
		just_switched_screen = false;
	}
	if (joystick.y_percentage == 0) {
		just_switched_unit = false;
	}
}

void change_goal(void)
{
	if ((system_info.display_state == STATE_GOAL_PROGRESS) && (system_info.goal_state == GOAL_SET)) {
		system_info.goal = 4 * potentiometer;
		if (system_info.goal >= 15000 - 200) {
			system_info.goal = 15000;
		} else if (system_info.goal <= 500) {
			system_info.goal = 500;
		}
	}
}

system_info_t joystick_task_execute(void)
{
	system_info = get_system_info();
	joystick_set_pos();
	joystick_set_direction();
	joystick_set_percentage();
	change_goal();
	return system_info;
}

joystick_info_t get_joystick_info(void) /* Program that calls the preceding functions */
{
	return joystick;
}





void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}



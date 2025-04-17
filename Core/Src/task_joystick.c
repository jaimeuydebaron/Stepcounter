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
#include "stdbool.h"
#include "pwm.h"
#include "stdlib.h"

/* Program */
#define TOLERANCE 200

#define RIGHT_MAX 485
#define LEFT_MAX 4095

#define UP_MAX 340
#define DOWN_MAX 4095

#define X_CENTRE 2280
#define Y_CENTRE 2290

#define PERCENT_SCALER 100
#define PERCENT_RESET 0

#define TEST_CHANGE_STEPS_SCALER 0.01
#define JOYSTICK_TRIGGER_THRESHOLD 55
#define GOAL_CHANGE_THRESHOLD 50

#define BUZZER_DURATION 1500
#define BUZZER_HALF_DUTY 50

#define MAX_GOAL 15000
#define MIN_GOAL 500
#define MAX_GOAL_THRESHOLD 200

static uint16_t raw_adc[3];
static joystick_info_t joystick;
static system_info_t system_info;

static bool just_switched_screen = false;
static bool just_switched_unit = false;
static bool goal_reached = false;
static bool buzzer_played = false;

static uint16_t buzzer_count;
static uint16_t potentiometer;
static uint16_t new_goal;

static uint16_t space_left;
static uint16_t space_right;
static uint16_t space_up;
static uint16_t space_down;


void joystick_get_pos(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
	potentiometer = raw_adc[0];
	joystick.y_pos = raw_adc[1];
	joystick.x_pos = raw_adc[2];
}

void testing_add_steps(void)
{
	if ((system_info.current_state == STATE_TESTING) && (system_info.steps <= system_info.goal)) {
		system_info.steps += joystick.y_percentage * TEST_CHANGE_STEPS_SCALER * system_info.goal / 100;
		if (system_info.steps >= system_info.goal) {
			system_info.steps = system_info.goal;
		}
	}
}

void testing_subtract_steps(void)
{
	if ((system_info.current_state == STATE_TESTING) && (system_info.steps >= 0)) {
		system_info.steps -= joystick.y_percentage * TEST_CHANGE_STEPS_SCALER * system_info.goal / 100;
		if (system_info.steps <= 0) {
			system_info.steps = 0;
		}
	}
}

void joystick_set_percentage(void)
{
	joystick.x_centre = X_CENTRE;
	joystick.y_centre = Y_CENTRE;

	space_left = LEFT_MAX - joystick.x_centre;
	space_right = joystick.x_centre - RIGHT_MAX;
	joystick.x_percentage = PERCENT_RESET;

	if (joystick.x_pos < (joystick.x_centre - TOLERANCE)) {
		joystick.x_percentage = PERCENT_SCALER * (joystick.x_centre - joystick.x_pos) / space_right;

	} else if (joystick.x_pos > (joystick.x_centre + TOLERANCE)) {
		joystick.x_percentage = PERCENT_SCALER * (joystick.x_pos - joystick.x_centre) / space_left;
	}

	space_up = joystick.y_centre - UP_MAX;
	space_down = DOWN_MAX - joystick.y_centre;
	joystick.y_percentage = PERCENT_RESET;
	if (joystick.y_pos < (joystick.y_centre - TOLERANCE)) {
		joystick.y_percentage = PERCENT_SCALER * (joystick.y_centre - joystick.y_pos) / space_up;
		testing_add_steps();
	} else if (joystick.y_pos > (joystick.y_centre + TOLERANCE)) {
		joystick.y_percentage = PERCENT_SCALER * (joystick.y_pos - joystick.y_centre) / space_down;
		testing_subtract_steps();
	}

}

void change_screen(void)
{
	if (joystick.x_percentage >= JOYSTICK_TRIGGER_THRESHOLD) {
		if ((joystick.x_pos < (joystick.x_centre - TOLERANCE)) && (just_switched_screen == false)){
			if (system_info.display_state >= 2) {
				system_info.display_state = 0;
				just_switched_screen = true;
			} else {
				system_info.display_state += 1;
				just_switched_screen = true;
			}
		} else if (joystick.x_pos > (joystick.x_centre + TOLERANCE) && (just_switched_screen == false)){
			if (system_info.display_state <= 0) {
				system_info.display_state = 2;
				just_switched_screen = true;
			} else {
				system_info.display_state -= 1;
				just_switched_screen = true;
			}
		}
	}
	if (joystick.x_percentage == 0) {
		just_switched_screen = false;
	}
}

void change_units(void)
{

	if (joystick.y_percentage >= JOYSTICK_TRIGGER_THRESHOLD) {
		if ((joystick.y_pos < (joystick.y_centre - TOLERANCE)) && (just_switched_unit == false)) {
			if ((system_info.display_state == STATE_CURRENT_STEPS) && (system_info.current_state == STATE_NORMAL_OPERATION)) {
				if (system_info.step_goal_units == STEPS) {
					system_info.step_goal_units = GOAL;
					just_switched_unit = true;
				} else {
					system_info.step_goal_units = STEPS;
					just_switched_unit = true;
				}
			}
			if ((system_info.display_state == STATE_DISTANCE_TRAVELLED) && (system_info.current_state == STATE_NORMAL_OPERATION)) {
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
	if (joystick.y_percentage == 0) {
		just_switched_unit = false;
	}

}



void change_goal(void)
{
	if ((system_info.display_state == STATE_GOAL_PROGRESS) && (system_info.goal_state == GOAL_SET)) {
		new_goal = 4 * potentiometer;

		// Only update if the change is significant (e.g., >50)
		if (abs(new_goal - system_info.goal) > GOAL_CHANGE_THRESHOLD) {
			system_info.goal = new_goal;

			// Clamp the goal value
			if (system_info.goal >= MAX_GOAL - MAX_GOAL_THRESHOLD) {
				system_info.goal = MAX_GOAL;
			} else if (system_info.goal <= MIN_GOAL) {
				system_info.goal = MIN_GOAL;
			}
		}
	}
}

void play_buzzer(void)
{
	if (system_info.steps >= system_info.goal) {
		goal_reached = true;
	} else {
		goal_reached = false;
	}

	if ((goal_reached == true) && (buzzer_played == false)) {
		buzzer_count = HAL_GetTick();
		pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, BUZZER_HALF_DUTY);
		buzzer_played = true;
	}

	if (HAL_GetTick() - buzzer_count >= BUZZER_DURATION) {
		pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, 0);
	}

	if (!goal_reached) {
		buzzer_played = false;
	}
}

system_info_t joystick_task_execute(void)
{
	system_info = get_system_info();
	joystick_get_pos();
	joystick_set_percentage();
	change_screen();
	change_units();
	change_goal();
	play_buzzer();
	return system_info;
}

joystick_info_t get_joystick_info(void)
{
	return joystick;
}



void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}



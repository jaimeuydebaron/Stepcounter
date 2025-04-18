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
#include "buttons.h"

/* Program */
#define TOLERANCE 1000

#define RIGHT_MAX 485
#define LEFT_MAX 4095

#define UP_MAX 340
#define DOWN_MAX 4095

#define X_CENTRE 2280
#define Y_CENTRE 2290

#define SPACE_LEFT LEFT_MAX - X_CENTRE
#define SPACE_RIGHT X_CENTRE -LEFT_MAX

#define SPACE_UP Y_CENTRE - UP_MAX
#define SPACE_DOWN DOWN_MAX - Y_CENTRE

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
#define MIN_GOAL_THRESHOLD 100

#define JOYSTICK_HOLD_THRESHOLD 1000
#define JOYSTICK_PRESS_THRESHOLD 100

static uint16_t raw_adc[3];
static joystick_info_t joystick;

static bool just_switched_screen = false;
static bool just_switched_unit = false;
static bool goal_reached = false;
static bool buzzer_played = false;

static uint16_t buzzer_count;
static uint16_t potentiometer;
static uint16_t new_goal;

static int16_t current_steps;
static display_state_t current_display_state;
static dist_units_t current_dist_units;
static step_goal_units_t current_goal_units;

static goal_state_t current_goal_state;
static uint16_t start_tick = 0;
static uint16_t stop_tick = 0;
static bool switch_goal = false;
static bool save_goal = false;
static uint16_t old_goal;

void joystick_get_pos(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
	potentiometer = raw_adc[0];
	joystick.y_pos = raw_adc[1];
	joystick.x_pos = raw_adc[2];
}

void testing_add_steps(void)
{
	system_info_t system_info = get_system_info();
	if ((system_info.current_state == STATE_TESTING) && (system_info.steps <= system_info.saved_goal)) {
		current_steps += joystick.y_percentage * TEST_CHANGE_STEPS_SCALER * system_info.saved_goal / 100;
	}
	if (system_info.steps >= system_info.saved_goal) {
		current_steps = system_info.saved_goal;
	}
	set_system_info_steps(current_steps);
}


void testing_subtract_steps(void)
{
	system_info_t system_info = get_system_info();
	if ((system_info.current_state == STATE_TESTING) && (system_info.steps >= 0)) {
		current_steps -= joystick.y_percentage * TEST_CHANGE_STEPS_SCALER * system_info.saved_goal / 100;
	}
	if (system_info.steps <= 0) {
		current_steps = 0;
	}
	set_system_info_steps(current_steps);
}

void joystick_set_percentage(void)
{
	joystick.x_percentage = PERCENT_RESET;
	if (joystick.x_pos < (X_CENTRE - TOLERANCE)) {
		joystick.x_percentage = PERCENT_SCALER * (X_CENTRE - joystick.x_pos) / SPACE_RIGHT;

	} else if (joystick.x_pos > (X_CENTRE + TOLERANCE)) {
		joystick.x_percentage = PERCENT_SCALER * (joystick.x_pos - X_CENTRE) / SPACE_LEFT;
	}
	joystick.y_percentage = PERCENT_RESET;
	if (joystick.y_pos < (Y_CENTRE - TOLERANCE)) {
		joystick.y_percentage = PERCENT_SCALER * (Y_CENTRE - joystick.y_pos) / SPACE_UP;
		testing_add_steps();
	} else if (joystick.y_pos > (Y_CENTRE + TOLERANCE)) {
		joystick.y_percentage = PERCENT_SCALER * (joystick.y_pos - Y_CENTRE) / SPACE_DOWN;
		testing_subtract_steps();
	}

}

void change_screen(void)
{
	system_info_t system_info = get_system_info();
	if ((joystick.x_pos < (X_CENTRE - TOLERANCE)) && (just_switched_screen == false) && (system_info.goal_state == GOAL_NORMAL)) {
		switch (system_info.display_state) {
		case STATE_CURRENT_STEPS:
			current_display_state = STATE_GOAL_PROGRESS;
			just_switched_screen = true;
			set_system_info_display(current_display_state);
		break;
		case STATE_GOAL_PROGRESS:
			current_display_state = STATE_DISTANCE_TRAVELLED;
			just_switched_screen = true;
			set_system_info_display(current_display_state);
		break;
		case STATE_DISTANCE_TRAVELLED:
			current_display_state = STATE_CURRENT_STEPS;
			just_switched_screen = true;
			set_system_info_display(current_display_state);
		break;
		default:

		break;

		}
	}
	if (joystick.x_pos > (X_CENTRE + TOLERANCE) && (just_switched_screen == false) && (system_info.goal_state == GOAL_NORMAL)) {
		switch (system_info.display_state) {
		case STATE_CURRENT_STEPS:
			current_display_state = STATE_DISTANCE_TRAVELLED;
			just_switched_screen = true;
			set_system_info_display(current_display_state);
		break;
		case STATE_DISTANCE_TRAVELLED:
			current_display_state = STATE_GOAL_PROGRESS;
			just_switched_screen = true;
			set_system_info_display(current_display_state);
		break;
		case STATE_GOAL_PROGRESS:
			current_display_state = STATE_CURRENT_STEPS;
			just_switched_screen = true;
			set_system_info_display(current_display_state);
		break;
		default:

		break;
		}
	}

	if ((joystick.x_pos <= 2600) && (joystick.x_pos >= 1900)) {
		just_switched_screen = false;
	}

}



void change_units(void)
{
	system_info_t system_info = get_system_info();
	if ((joystick.y_pos < (Y_CENTRE - TOLERANCE)) && (just_switched_unit == false)) {
		if ((system_info.display_state == STATE_CURRENT_STEPS) && (system_info.current_state == STATE_NORMAL_OPERATION)) {
			if (system_info.step_goal_units == STEPS) {
				current_goal_units = GOAL;
				just_switched_unit = true;
				set_system_info_step_goal_units(current_goal_units);
			} else {
				current_goal_units = STEPS;
				just_switched_unit = true;
				set_system_info_step_goal_units(current_goal_units);
			}
		}
		if ((system_info.display_state == STATE_DISTANCE_TRAVELLED) && (system_info.current_state == STATE_NORMAL_OPERATION)) {
			if (system_info.dist_units == KM) {
				current_dist_units = YD;
				just_switched_unit = true;
				set_system_info_step_dist_units(current_dist_units);
			} else {
				current_dist_units = KM;
				just_switched_unit = true;
				set_system_info_step_dist_units(current_dist_units);
			}
		}
	}
	if ((joystick.y_pos <= 2600) && (joystick.y_pos >= 1900)) {
		just_switched_unit = false;
	}

}

void switch_to_goal_setting(void)
{
	system_info_t system_info = get_system_info();
	old_goal = system_info.saved_goal;
	if ((system_info.display_state == STATE_GOAL_PROGRESS)) {
		switch (buttons_checkButton(JOYSTICK)) {
		case PUSHED:
			start_tick = HAL_GetTick();
			save_goal = false;
		break;
		case RELEASED:
			stop_tick = HAL_GetTick();
		break;
		case NO_CHANGE:
		break;
		default:
		break;
		}
		if ((system_info.goal_state == GOAL_NORMAL) && (stop_tick - start_tick >= JOYSTICK_HOLD_THRESHOLD)) {
			switch_goal = !switch_goal;
			stop_tick = 0;
			start_tick = 0;
		}
		if ((system_info.goal_state == GOAL_SET) && (stop_tick - start_tick >= JOYSTICK_HOLD_THRESHOLD)) {
			switch_goal = !switch_goal;
			stop_tick = 0;
			start_tick = 0;
			save_goal = true;
		}
		if ((system_info.goal_state == GOAL_SET) && (stop_tick - start_tick < JOYSTICK_HOLD_THRESHOLD) && (stop_tick - start_tick > JOYSTICK_PRESS_THRESHOLD)) {
			switch_goal = !switch_goal;
			stop_tick = 0;
			start_tick = 0;
			save_goal = false;
		}
		if (switch_goal) {
			current_goal_state = GOAL_SET;
		} else {
			current_goal_state = GOAL_NORMAL;
		}
		if (save_goal == true) {
			set_system_info_saved_goal(new_goal);
		} else if (save_goal == false) {
			set_system_info_saved_goal(old_goal);
		}
	} else {
		switch (buttons_checkButton(JOYSTICK)) {
		default:
			set_system_info_goal_state(GOAL_NORMAL);
		break;
		}
	}
	set_system_info_goal_state(current_goal_state);
}

void change_goal(void)
{
	system_info_t system_info = get_system_info();
	if ((system_info.display_state == STATE_GOAL_PROGRESS) && (system_info.goal_state == GOAL_SET)) {
		new_goal = 3.8 * potentiometer;
		if (abs(new_goal - system_info.displayed_goal) > GOAL_CHANGE_THRESHOLD) {
			if (new_goal >= MAX_GOAL - MAX_GOAL_THRESHOLD) {
				new_goal = MAX_GOAL;
			} else if (new_goal <= MIN_GOAL + MIN_GOAL_THRESHOLD) {
				new_goal = MIN_GOAL;
			}

			set_system_info_displayed_goal(new_goal);
		}

	}
}

void play_buzzer(void)
{
	system_info_t system_info = get_system_info();
	if (system_info.steps >= system_info.saved_goal) {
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

void joystick_task_execute(void)
{
	joystick_get_pos();
	joystick_set_percentage();
	change_screen();
	change_units();
	switch_to_goal_setting();
	change_goal();
	play_buzzer();
}


void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}



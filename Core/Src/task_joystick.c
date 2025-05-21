/*
 * task_joystick.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */

// System includes
#include "stdlib.h" // For abs function

// HAL layer includes
#include "app.h"
#include "adc.h"
#include "pwm.h"
#include "buttons.h"

// Written module includes
#include "task_joystick.h"
#include "task_buzzer.h"
#include "task_steps.h"
#include "task_goal.h"

/* Program */

// Joystick Center Calibration and Tolerance
#define JOYSTICK_TOLERANCE 400
#define X_CENTRE 2280
#define Y_CENTRE 2290

// Joystick Movement Bounds
#define RIGHT_MAX 485
#define LEFT_MAX 4095
#define UP_MAX 340
#define DOWN_MAX 4095

// Joystick Movement Space Calculations
#define SPACE_LEFT abs(LEFT_MAX - X_CENTRE)
#define SPACE_RIGHT abs(X_CENTRE - LEFT_MAX)
#define SPACE_UP abs(Y_CENTRE - UP_MAX)
#define SPACE_DOWN abs(DOWN_MAX - Y_CENTRE)

// Percentage Scaling Constants
#define PERCENT_SCALER 100
#define PERCENT_RESET 0

// Testing State Step Change Parameters
#define TEST_CHANGE_STEPS_SCALER 0.01



// Joystick Hold/Press Time Thresholds
#define JOYSTICK_PRESS_THRESHOLD 10

// ADC and Joystick Position Data (used in joystick_get_pos)
static uint16_t raw_adc[3];
static joystick_info_t joystick;

static uint16_t potentiometer;


// Joystick Screen & Unit Switching Flags (used in change_screen, change_units)
static bool just_switched_screen = false;
static bool just_switched_unit = false;
static bool moved_left;
static bool moved_right;

// Display and Unit State Variables (used in change_screen, change_units)
static display_state_t current_display_state = STATE_CURRENT_STEPS;
static dist_units_t current_dist_units;
static step_goal_units_t current_goal_units;

static display_state_t prev_display_state;

// Initialize joystick struct
void joystick_init(void)
{
    joystick.x_pos = X_CENTRE;
    joystick.y_pos = Y_CENTRE;
    joystick.x_percentage = PERCENT_RESET;
    joystick.y_percentage = PERCENT_RESET;

    raw_adc[1] = Y_CENTRE;
    raw_adc[2] = X_CENTRE;
}

// Gets joystick info
joystick_info_t get_joystick_info(void)
{
	return joystick;
}

// Reads joystick and potentiometer ADC values and updates their positions
void joystick_get_pos(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
	potentiometer = raw_adc[0];
	joystick.y_pos = raw_adc[1];
	joystick.x_pos = raw_adc[2];
}

// Converts raw joystick X/Y positions to percentage values and triggers step changes
void joystick_set_percentage(void)
{
	joystick.x_percentage = PERCENT_RESET;
	if (joystick.x_pos < (X_CENTRE - JOYSTICK_TOLERANCE)) {
		joystick.x_percentage = PERCENT_SCALER * (X_CENTRE - joystick.x_pos) / SPACE_RIGHT;
	} else if (joystick.x_pos > (X_CENTRE + JOYSTICK_TOLERANCE)) {
		joystick.x_percentage = PERCENT_SCALER * (joystick.x_pos - X_CENTRE) / SPACE_LEFT;
	}
	joystick.y_percentage = PERCENT_RESET;
	if (joystick.y_pos < (Y_CENTRE - JOYSTICK_TOLERANCE)) {
		joystick.y_percentage = PERCENT_SCALER * (Y_CENTRE - joystick.y_pos) / SPACE_UP;
		testing_add_steps();
	} else if (joystick.y_pos > (Y_CENTRE + JOYSTICK_TOLERANCE)) {
		joystick.y_percentage = PERCENT_SCALER * (joystick.y_pos - Y_CENTRE) / SPACE_DOWN;
		testing_subtract_steps();
	}
}

// Switch-case to change the screens
void screen_change_handler(system_info_states_t system_info_states)
{
	switch (system_info_states.display_state) {
		case STATE_CURRENT_STEPS:
			current_display_state = moved_left ? STATE_GOAL_PROGRESS : STATE_DISTANCE_TRAVELLED;
			prev_display_state = STATE_CURRENT_STEPS;
			break;
		case STATE_GOAL_PROGRESS:
			current_display_state = moved_left ? STATE_DISTANCE_TRAVELLED : STATE_CURRENT_STEPS;
			prev_display_state = STATE_GOAL_PROGRESS;
			break;
		case STATE_DISTANCE_TRAVELLED:
			current_display_state = moved_left ? STATE_CURRENT_STEPS : STATE_GOAL_PROGRESS;
			prev_display_state = STATE_DISTANCE_TRAVELLED;
			break;
		default:
			break;
	}
}

// Determines whether a screen change is required
void detect_change_screen(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	if (!just_switched_screen && system_info_states.goal_state == GOAL_NORMAL) {
		moved_left  = joystick.x_pos < (X_CENTRE - JOYSTICK_TOLERANCE);
		moved_right = joystick.x_pos > (X_CENTRE + JOYSTICK_TOLERANCE);
		if (moved_left || moved_right) {
			screen_change_handler(system_info_states);
			just_switched_screen = true;
		}
		set_system_info_display(current_display_state);
	}
	if (joystick.x_pos <= X_CENTRE + JOYSTICK_TOLERANCE && joystick.x_pos >= X_CENTRE - JOYSTICK_TOLERANCE) {
		just_switched_screen = false;
	}
}

// Toggles between goal and distance units (e.g., STEPS <-> GOAL, KM <-> YD)
void change_units(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	system_info_units_t system_info_units = get_system_info_units();
	if (joystick.y_pos < (Y_CENTRE - JOYSTICK_TOLERANCE) && !just_switched_unit && system_info_states.current_state == STATE_NORMAL_OPERATION) {
		if (system_info_states.display_state == STATE_CURRENT_STEPS) {
			current_goal_units = (system_info_units.step_goal_units == STEPS) ? GOAL : STEPS;
			set_system_info_step_goal_units(current_goal_units);
			just_switched_unit = true;
		}
		if (system_info_states.display_state == STATE_DISTANCE_TRAVELLED) {
			current_dist_units = (system_info_units.dist_units == KM) ? YD : KM;
			set_system_info_step_dist_units(current_dist_units);
			just_switched_unit = true;
		}
	}
	if (joystick.y_pos <= Y_CENTRE + JOYSTICK_TOLERANCE && joystick.y_pos >= Y_CENTRE - JOYSTICK_TOLERANCE) {
		just_switched_unit = false;
	}
}

// Main joystick task handler; updates all joystick-related logic each cycle
void joystick_task_execute(void)
{
	joystick_get_pos();
	joystick_set_percentage();
	detect_change_screen();
	change_units();
	switch_to_goal_setting();
	change_goal(potentiometer);
	play_buzzer();
}

// ADC conversion complete callback
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}

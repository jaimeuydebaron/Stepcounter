/*
 * task_steps.c
 *
 *  Created on: May 21, 2025
 *      Author: User
 */

// Private includes
#include "app.h"
#include "task_joystick.h"

#define STEP_INCREMENT 80                // Steps to increment when UP button is pressed

/* Program */

// Steps Control Variables
static int32_t current_steps;
static int32_t steps;

// Increases step count during testing based on joystick Y-axis movement
void testing_add_steps(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	system_info_steps_t system_info_steps = get_system_info_steps();
	system_info_goal_t system_info_goal = get_system_info_goal();
	joystick_info_t joystick = get_joystick_info();
	if (system_info_states.current_state == STATE_TESTING && system_info_steps.steps <= system_info_goal.saved_goal && system_info_states.goal_state == GOAL_NORMAL) {
		current_steps = system_info_steps.steps;
		current_steps += (joystick.y_percentage / 100.0f) * (system_info_goal.saved_goal * 0.01f);
		if (current_steps >= system_info_goal.saved_goal) {
			current_steps = system_info_goal.saved_goal;
		}
		set_system_info_steps(current_steps);
	}
}

// Decreases step count during testing based on joystick Y-axis movement
void testing_subtract_steps(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	system_info_steps_t system_info_steps = get_system_info_steps();
	system_info_goal_t system_info_goal = get_system_info_goal();
	joystick_info_t joystick = get_joystick_info();
	if (system_info_states.current_state == STATE_TESTING && system_info_steps.steps >= 0 && system_info_states.goal_state == GOAL_NORMAL) {
		current_steps = system_info_steps.steps;
		current_steps -= (joystick.y_percentage / 100.0f) * (system_info_goal.saved_goal * 0.01f);
		if (current_steps <= 0) {
			current_steps = 0;
		}
		set_system_info_steps(current_steps);
	}
}

// Adds a step when peak is detected
void add_real_step(void)
{
	system_info_steps_t system_info_steps = get_system_info_steps();
	steps = system_info_steps.steps;
	steps += 1;
	set_system_info_steps(steps);
}

// Adds 80 steps when switch 1 is pressed
void add_eighty_steps(void)
{
	system_info_steps_t system_info_steps = get_system_info_steps();
	steps = system_info_steps.steps;
	steps += STEP_INCREMENT;
	set_system_info_steps(steps);
}

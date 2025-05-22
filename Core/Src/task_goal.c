/*
 * task_goal.c
 *
 *  Created on: May 21, 2025
 *      Author: User
 */

#include "stdlib.h"
#include "app.h"
#include "task_joystick.h"
#include "buttons.h"
#include "task_goal.h"

// Joystick hold for 1s threshold
#define JOYSTICK_HOLD_THRESHOLD 1000

/* Program */

// Goal Setting State Variables (used in switch_to_goal_setting)
static goal_state_t current_goal_state;
static uint32_t start_tick;
static bool switch_goal = false;
static bool save_goal = false;
static bool toggle_counter = false;
static uint16_t old_goal;
static uint32_t duration;
static uint16_t new_goal;

// Goal Adjustment Thresholds
#define GOAL_CHANGE_THRESHOLD 50
#define HALF_GOAL_CHANGE_THRESHOLD 25

// Goal Limit Definitions
#define MAX_GOAL 15000
#define MIN_GOAL 500
#define MAX_GOAL_THRESHOLD 200
#define MIN_GOAL_THRESHOLD 100

// Potentiometer Movement Bounds
#define POTENTIOMETER_MAX 4095
#define POTENTIOMETER_MIN 195

// Detects long press of joystick button to switch between goal states (NORMAL <-> SET)
void handle_goal_toggle(system_info_states_t system_info_states)
{
	system_info_goal_t system_info_goal = get_system_info_goal();
	old_goal = system_info_goal.saved_goal;

	switch (buttons_checkButton(JOYSTICK)) {
	case PUSHED:
		if (!toggle_counter) {
			start_tick = HAL_GetTick();  // Start timing on press
			toggle_counter = true;
		}
		break;
	case RELEASED:
		toggle_counter = false;
		duration = HAL_GetTick() - start_tick;  // Update duration on release
		if (duration < JOYSTICK_HOLD_THRESHOLD) {  // Quick press
			if (system_info_states.goal_state == GOAL_SET) {
				switch_goal = !switch_goal;
			}
			save_goal = false;
		}
		break;
	case NO_CHANGE:
	default:
		if (toggle_counter) {
			duration = HAL_GetTick() - start_tick;
			if (duration >= JOYSTICK_HOLD_THRESHOLD) {  // Long press
				switch_goal = !switch_goal;
				save_goal = (system_info_states.goal_state == GOAL_SET);
				toggle_counter = false;
			}
		}
		break;
	}
	current_goal_state = switch_goal ? GOAL_SET : GOAL_NORMAL;
	if (save_goal) {
		set_system_info_saved_goal(system_info_goal.displayed_goal);
	} else {
		set_system_info_saved_goal(old_goal);
	}
}

// Reset the goal state
void reset_goal_state(void)
{
	toggle_counter = false;
	switch (buttons_checkButton(JOYSTICK)) {
	default:
		set_system_info_goal_state(GOAL_NORMAL);
		break;
	}
}

// Switch between goal setting and goal progress
void switch_to_goal_setting(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	if (system_info_states.display_state == STATE_GOAL_PROGRESS) {
		handle_goal_toggle(system_info_states);
	} else {
		reset_goal_state();
	}
	set_system_info_goal_state(current_goal_state);
}

// Updates the goal value from the potentiometer input when in GOAL_SET state
void change_goal(uint16_t potentiometer)
{
	system_info_states_t system_info_states = get_system_info_states();
	system_info_goal_t system_info_goal = get_system_info_goal();
	if ((system_info_states.display_state == STATE_GOAL_PROGRESS) && (system_info_states.goal_state == GOAL_SET)) {
		float pot_normalized = (float)(potentiometer - POTENTIOMETER_MIN) / (POTENTIOMETER_MAX - POTENTIOMETER_MIN);
		uint16_t mapped_goal = MIN_GOAL + (uint16_t)(pot_normalized * (MAX_GOAL - MIN_GOAL));
		new_goal = (mapped_goal + HALF_GOAL_CHANGE_THRESHOLD) / GOAL_CHANGE_THRESHOLD * GOAL_CHANGE_THRESHOLD;
		if (new_goal > MAX_GOAL) new_goal = MAX_GOAL;
		if (new_goal < MIN_GOAL) new_goal = MIN_GOAL;
		if (abs(new_goal - system_info_goal.displayed_goal) > GOAL_CHANGE_THRESHOLD) {
			set_system_info_displayed_goal(new_goal);
		}
	}
}

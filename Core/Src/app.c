/*
 * app.c
 *
 *  Created on: Mar 7, 2025
 *      Author: juy13
 */

/* Include statements */

// HAL layer includes
#include "main.h"
#include "gpio.h"
#include "stdint.h"
#include "rgb.h"
#include "app.h"
#include "buttons.h"
#include "lp_filter.h"

// Written module includes
#include "task_blinky.h"
#include "task_buttons.h"
#include "task_joystick.h"
#include "task_display.h"
#include "task_pwm.h"
#include "task_imu.h"

/* Program */

// Scheduler definitions
#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

#define BLINKY_FREQUENCY_HZ 2
#define BUTTON_TASK_FREQUENCY_HZ 67
#define JOYSTICK_TASK_FREQUENCY_HZ 67
#define DISPLAY_TASK_FREQUENCY_HZ 7
#define IMU_TASK_FREQUENCY_HZ 200

#define BLINKY_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define JOYSTICK_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/JOYSTICK_TASK_FREQUENCY_HZ)
#define DISPLAY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/DISPLAY_TASK_FREQUENCY_HZ)
#define IMU_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/IMU_TASK_FREQUENCY_HZ)

// Starting system information
#define STARTING_STEPS 0
#define STARTING_DISTANCE 0
#define STARTING_GOAL 1000

// Scheduler variables
static uint32_t blinkyNextRun;
static uint32_t buttonTaskNextRun;
static uint32_t joystickTaskNextRun;
static uint32_t displayTaskNextRun;
static uint32_t imuTaskNextRun;

// System information structure
static system_info_states_t system_info_states;
static system_info_units_t system_info_units;
static system_info_steps_t system_info_steps;
static system_info_goal_t system_info_goal;

void system_info_init(void)
{
	// States
	system_info_states.prev_state = STATE_NORMAL_OPERATION;
	system_info_states.current_state = STATE_NORMAL_OPERATION;
	system_info_states.display_state = STATE_CURRENT_STEPS;
	system_info_states.goal_state = GOAL_NORMAL;

	// Current steps display units
	system_info_units.step_goal_units = STEPS;

	// Distance travelled display units
	system_info_units.dist_units = KM;

	// Steps
	system_info_steps.steps = STARTING_STEPS;
	system_info_steps.distance = STARTING_DISTANCE;

	// Goal
	system_info_goal.saved_goal = STARTING_GOAL;
	system_info_goal.displayed_goal = system_info_goal.saved_goal;
}

// Main scheduler
void app_main(void)
{
	// Scheduler frequencies
	blinkyNextRun = HAL_GetTick() + BLINKY_PERIOD_TICKS;
	buttonTaskNextRun = HAL_GetTick() + BUTTON_TASK_PERIOD_TICKS;
	joystickTaskNextRun = HAL_GetTick() + JOYSTICK_TASK_PERIOD_TICKS;
	displayTaskNextRun = HAL_GetTick() + DISPLAY_TASK_PERIOD_TICKS;
	imuTaskNextRun = HAL_GetTick() + IMU_TASK_PERIOD_TICKS;

	// Initialize
	pwm_init();
	display_init();
	system_info_init();
	joystick_init();
	imu_init();
	filter_init();

	// Turn off all DS LEDs before program run
	rgb_led_all_off();

	while (1)
	{
		uint32_t ticks = HAL_GetTick();
		if (ticks > blinkyNextRun) {
			blinky_task_execute();
			blinkyNextRun += BLINKY_PERIOD_TICKS;
		}
		if (ticks > buttonTaskNextRun) {
			button_task_execute();
			buttonTaskNextRun += BUTTON_TASK_PERIOD_TICKS;
		}
		if (ticks > joystickTaskNextRun) {
			joystick_task_execute();
			joystickTaskNextRun += JOYSTICK_TASK_PERIOD_TICKS;
		}
		if (ticks > displayTaskNextRun) {
			display_task_execute();
			displayTaskNextRun += DISPLAY_TASK_PERIOD_TICKS;
		}
		if (ticks > imuTaskNextRun) {
			imu_task_execute();
			imuTaskNextRun += IMU_TASK_PERIOD_TICKS;
		}
	}
}

// Getting function for system_info elements
system_info_states_t get_system_info_states(void)
{
	return system_info_states;
}

system_info_units_t get_system_info_units(void)
{
	return system_info_units;
}

system_info_steps_t get_system_info_steps(void)
{
	return system_info_steps;
}

system_info_goal_t get_system_info_goal(void)
{
	return system_info_goal;
}


// Setting functions for system_info elements
void set_system_info_display(display_state_t current_display_state)
{
	system_info_states.display_state = current_display_state;
}

void set_system_info_current_state(main_state_t current_main_state)
{
	system_info_states.current_state = current_main_state;
}

void set_system_info_prev_state(main_state_t prev_main_state)
{
	system_info_states.prev_state = prev_main_state;
}

void set_system_info_goal_state(goal_state_t current_goal_state)
{
	system_info_states.goal_state = current_goal_state;
}

void set_system_info_step_goal_units(step_goal_units_t current_goal_units)
{
	system_info_units.step_goal_units = current_goal_units;
}

void set_system_info_step_dist_units(dist_units_t current_dist_units)
{
	system_info_units.dist_units = current_dist_units;
}

void set_system_info_steps(int16_t current_steps)
{
	system_info_steps.steps = current_steps;
}

void set_system_info_distance(uint16_t current_distance)
{
	system_info_steps.distance = current_distance;
}

void set_system_info_displayed_goal(uint16_t current_displayed_goal)
{
	system_info_goal.displayed_goal = current_displayed_goal;
}

void set_system_info_saved_goal(uint16_t current_saved_goal)
{
	system_info_goal.saved_goal = current_saved_goal;
}

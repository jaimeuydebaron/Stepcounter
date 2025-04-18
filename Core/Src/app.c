/*
 * app.c
 *
 *  Created on: Mar 7, 2025
 *      Author: juy13
 */
/* Includes -----------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "stdint.h"

/* Private includes ---------------------------------------------------------*/
#include "rgb.h"
#include "app.h"
#include "buttons.h"
#include "adc.h"
#include "task_blinky.h"
#include "task_buttons.h"
#include "task_joystick.h"
#include "task_display.h"
#include "task_pwm.h"
#include "pwm.h"


/* Private definitions ------------------------------------------------------*/
#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

#define BLINKY_FREQUENCY_HZ 2
#define BUTTON_TASK_FREQUENCY_HZ 67
#define JOYSTICK_TASK_FREQUENCY_HZ 67
#define DISPLAY_TASK_FREQUENCY_HZ 7

#define BLINKY_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define JOYSTICK_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/JOYSTICK_TASK_FREQUENCY_HZ)
#define DISPLAY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/DISPLAY_TASK_FREQUENCY_HZ)

static uint32_t blinkyNextRun = 0;
static uint32_t buttonTaskNextRun = 0;
static uint32_t joystickTaskNextRun = 0;
static uint32_t displayTaskNextRun = 0;
static system_info_t system_info;

void system_info_init(void)
{
	system_info.prev_state = STATE_NORMAL_OPERATION;
	system_info.current_state = STATE_NORMAL_OPERATION;
	system_info.display_state = STATE_CURRENT_STEPS;
	system_info.goal_state = GOAL_NORMAL;
	system_info.step_goal_units = STEPS;
	system_info.dist_units = KM;
	system_info.steps = 0;
	system_info.distance = 0;
	system_info.saved_goal = 1000;
	system_info.displayed_goal = system_info.saved_goal;
}

system_info_t get_system_info(void)
{
	return system_info;
}

void set_system_info_display(display_state_t current_display_state)
{
	system_info.display_state = current_display_state;
}

void set_system_info_current_state(main_state_t current_main_state)
{
	system_info.current_state = current_main_state;
}

void set_system_info_prev_state(main_state_t prev_main_state)
{
	system_info.prev_state = prev_main_state;
}

void set_system_info_goal_state(goal_state_t current_goal_state)
{
	system_info.goal_state = current_goal_state;
}

void set_system_info_step_goal_units(step_goal_units_t current_goal_units)
{
	system_info.step_goal_units = current_goal_units;
}


void set_system_info_step_dist_units(dist_units_t current_dist_units)
{
	system_info.dist_units = current_dist_units;
}

void set_system_info_steps(int16_t current_steps)
{
	system_info.steps = current_steps;
}

void set_system_info_distance(uint16_t current_distance)
{
	system_info.distance = current_distance;
}

void set_system_info_displayed_goal(uint16_t current_displayed_goal)
{
	system_info.displayed_goal = current_displayed_goal;
}

void set_system_info_saved_goal(uint16_t current_saved_goal)
{
	system_info.saved_goal = current_saved_goal;
}

void app_main(void)
{
	rgb_led_all_off(); // Turn off all DS LEDs before program run
	blinkyNextRun = HAL_GetTick() + BLINKY_PERIOD_TICKS;
	buttonTaskNextRun = HAL_GetTick() + BUTTON_TASK_PERIOD_TICKS;
	joystickTaskNextRun = HAL_GetTick() + JOYSTICK_TASK_PERIOD_TICKS;
	displayTaskNextRun = HAL_GetTick() + DISPLAY_TASK_PERIOD_TICKS;
	pwm_init();
	display_init();
	system_info_init();


	HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);

	while (1)
	{
		uint32_t ticks = HAL_GetTick();

		if (ticks > blinkyNextRun)
		{
			blinky_task_execute();
			blinkyNextRun += BLINKY_PERIOD_TICKS;
		}
		if (ticks > buttonTaskNextRun)
		{
			button_task_execute();
			buttonTaskNextRun += BUTTON_TASK_PERIOD_TICKS;

		}
		if (ticks > joystickTaskNextRun)
		{
			joystick_task_execute();
			joystickTaskNextRun += JOYSTICK_TASK_PERIOD_TICKS;
		}
		if (ticks > displayTaskNextRun)
		{

			display_task_execute();
			displayTaskNextRun += DISPLAY_TASK_PERIOD_TICKS;
		}

	}
}




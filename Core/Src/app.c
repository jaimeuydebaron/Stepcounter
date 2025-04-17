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
#define DISPLAY_TASK_FREQUENCY_HZ 4

#define BLINKY_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define JOYSTICK_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/JOYSTICK_TASK_FREQUENCY_HZ)
#define DISPLAY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/DISPLAY_TASK_FREQUENCY_HZ)

static uint32_t blinkyNextRun = 0;
static uint32_t buttonTaskNextRun = 0; \
static uint32_t joystickTaskNextRun = 0;
static uint32_t displayTaskNextRun = 0;
static joystick_info_t joystick;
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
	system_info.goal = 1000;
	system_info.temp_count = 0;
}

system_info_t get_system_info(void)
{
	return system_info;
}

void set_system_info_display(display_state_t current_display_state)
{
	system_info.display_state = display_state;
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

void app_main(void) /* Differential scheduler to call tasks at different frequencies */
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
			system_info = button_task_execute();
			buttonTaskNextRun += BUTTON_TASK_PERIOD_TICKS;

		}
		if (ticks > joystickTaskNextRun)
		{
			system_info = joystick_task_execute();
			joystick = get_joystick_info();

			joystickTaskNextRun += JOYSTICK_TASK_PERIOD_TICKS;
		}
		if (ticks > displayTaskNextRun)
		{

			display_task_execute();
			displayTaskNextRun += DISPLAY_TASK_PERIOD_TICKS;
		}
//		pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, 50);
	}
}




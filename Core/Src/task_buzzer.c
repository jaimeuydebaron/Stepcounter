/*
 * task_buzzer.c
 *
 *  Created on: May 21, 2025
 *      Author: User
 */

// HAL Layer Includes
#include "pwm.h"

// Private includes
#include "app.h"

// Buzzer Feedback Constants
#define BUZZER_DURATION 1500
#define BUZZER_HALF_DUTY 50

/* Program */

// Buzzer Logic State (used in play_buzzer)
static bool goal_reached = false;
static bool buzzer_played = false;
static uint32_t buzzer_count;

// Plays buzzer when goal is reached and ensures it only plays once
void play_buzzer(void)
{
	system_info_goal_t system_info_goal = get_system_info_goal();
	system_info_steps_t system_info_steps = get_system_info_steps();
	static int16_t last_step;
	if (system_info_steps.steps == system_info_goal.saved_goal || (system_info_steps.steps > system_info_goal.saved_goal && last_step < system_info_goal.saved_goal)) {
		goal_reached = true;
	} else {
		goal_reached = false;
		buzzer_played = false;
	}
	if (goal_reached && !buzzer_played) {
		buzzer_count = HAL_GetTick();
		pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, BUZZER_HALF_DUTY);
		buzzer_played = true;
	}
	if (HAL_GetTick() - buzzer_count >= BUZZER_DURATION) {
		pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, 0);
	}
	last_step = system_info_steps.steps;
}

/*
 * task_pwm.c
 *
 *  Created on: Mar 14, 2025
 *      Author: juy13
 */

/* Include statements */

// HAL layer includes
#include "tim.h"
#include "pwm.h"

/* Program */

// Duty cycle constants
#define DUTY_PERCENT_INCREASE 10
#define MAX_DUTY 100

#define PERCENT_SCALE 100

// Duty cycle variable
static uint8_t duty_cycle = 0;

// Program to initialise the pwm module
void pwm_init(void)
{
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, duty_cycle);
}

// Program that increases the brightness of DS1 by 10% per press using the pwm module
void pwm_task(void)
{
	duty_cycle = duty_cycle + DUTY_PERCENT_INCREASE;

	if (duty_cycle > MAX_DUTY) {
		duty_cycle = 0;
	}
	pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, duty_cycle);
}


/*
 * task_pwm.c
 *
 *  Created on: Mar 14, 2025
 *      Author: juy13
 */

/* Include statements */
#include "stdint.h"
#include "tim.h"
#include "stdbool.h"
#include "pwm.h"

/* Program */
#define DUTY_PERCENT_INCREASE 10
#define MAX_DUTY 100

static uint8_t duty_cycle = 0;

void pwm_init(void) /* Program to initialise the pwm module */
{
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, duty_cycle);
}

void pwm_task(void) /* Program that increases the brightness of DS1 by 10% per press using the pwm module */
{
	duty_cycle = duty_cycle + DUTY_PERCENT_INCREASE;

	if (duty_cycle > DUTY_PERCENT_INCREASE) {
		duty_cycle = 0;
	}
	pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, duty_cycle);
}


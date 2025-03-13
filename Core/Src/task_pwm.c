/*
 * task_pwm.c
 *
 *  Created on: Mar 14, 2025
 *      Author: juy13
 */

#include "stdint.h"
#include "tim.h"
#include "stdbool.h"
#include "pwm.h"

#define duty_percent_increase 25
#define max_duty 100


static uint8_t duty_cycle = 0;

void pwm_init(void)
{
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, duty_cycle);
}

void pwm_task(void)
{
	duty_cycle = duty_cycle + duty_percent_increase;

	if (duty_cycle > max_duty) {
		duty_cycle = 0;
	}
	pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, duty_cycle);
}


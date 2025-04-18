/*
 * task_blinky.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */

// HAL layer includes
#include "gpio.h"
#include "app.h"

/* Program */

void blinky_task_execute(void)
{
	system_info_t system_info = get_system_info();
	if (system_info.current_state == STATE_TESTING) {
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
	} else {
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
	}
}

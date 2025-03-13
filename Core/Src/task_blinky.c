/*
 * task_blinky.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

#include "gpio.h"

void blinky_task_execute(void)
{
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
}

/*
 * task_blinky.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */
#include "gpio.h"

/* Program */
void blinky_task_execute(void) /* Toggles pin PA5, corresponding to LD1 on the Nucleo board */
{
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
}

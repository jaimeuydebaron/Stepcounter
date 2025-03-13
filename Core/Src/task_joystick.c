/*
 * task_joystick.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */


#include "stdint.h"
#include "gpio.h"
#include "adc.h"

static uint16_t raw_adc[2];

uint16_t joystick_task_execute(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);

	return raw_adc;
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}

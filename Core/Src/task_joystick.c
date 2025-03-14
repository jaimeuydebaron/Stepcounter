/*
 * task_joystick.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */


#include "stdint.h"
#include "gpio.h"
#include "adc.h"
#include "task_joystick.h"


#define TOLERANCE 200

static uint16_t raw_adc[2];
static joystick_info_t joystick_info;



void joystick_set_pos(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);
	joystick_info.y_pos = raw_adc[0];
	joystick_info.x_pos = raw_adc[1];
}

void joystick_set_direction(void)
{
	uint16_t center_pos_x = 2280;
	uint16_t center_pos_y = 2290;

	if (joystick_info.x_pos < (center_pos_x - TOLERANCE))
	{
		joystick_info.x_direction = "R";
	}
	else if (joystick_info.x_pos > (center_pos_x + TOLERANCE))
	{
		joystick_info.x_direction = "L";
	} else {
		joystick_info.x_direction = "C";
	}

	if (joystick_info.y_pos < (center_pos_y - TOLERANCE))
	{
		joystick_info.y_direction = "U";
	}
	else if (joystick_info.y_pos > (center_pos_y + TOLERANCE))
	{
		joystick_info.y_direction = "D";
	} else {
		joystick_info.y_direction = "C";
	}
}

//void joystick_set_centre(void)
//{
//	uint16_t center_pos_x = joystick_info.x_pos;
//	uint16_t center_pos_y = joystick_info.y_pos;
//
//	if (joystick_info.x_pos )
//
//}


joystick_info_t joystick_task_execute(void)
{
	joystick_set_pos();
	joystick_set_direction();
	return joystick_info;
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}


//
//char joystick_direction_x(void)
//{
//	char direction_y = "C";
//
//	uint16_t pos_y = raw_adc[0];
//
//
//	uint16_t center_pos_y = 2290;
//
//	if (pos_x < center_pos_x)
//	{
//		direction_y = "U";
//	}
//	else if (pos_x > center_pos_x)
//	{
//		direction_y = "D";
//	}
//
//	return direction_y;
//}

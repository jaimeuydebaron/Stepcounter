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
#define RIGHT_MAX 340
#define LEFT_MAX 4095
#define UP_MAX 340
#define DOWN_MAX 4095

static uint16_t raw_adc[2];
static joystick_info_t joystick;



void joystick_set_pos(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 2);
	joystick.y_pos = raw_adc[0];
	joystick.x_pos = raw_adc[1];
}

void joystick_set_direction(void)
{
	joystick.x_centre = 2280;
	joystick.y_centre = 2290;

	if (joystick.x_pos < (joystick.x_centre - TOLERANCE))
	{
		joystick.x_direction = "R";
	}
	else if (joystick.x_pos > (joystick.x_centre + TOLERANCE))
	{
		joystick.x_direction = "L";
	} else
	{
		joystick.x_direction = "C";
	}

	if (joystick.y_pos < (joystick.y_centre - TOLERANCE))
	{
		joystick.y_direction = "U";
	}
	else if (joystick.y_pos > (joystick.y_centre + TOLERANCE))
	{
		joystick.y_direction = "D";
	} else
	{
		joystick.y_direction = "C";
	}
}

void joystick_set_percentage(void)
{

//	if (joystick.x_pos < (joystick.x_centre - TOLERANCE))
//	{
//		joystick.x_percentage = (RIGHT_MAX / joystick.x_pos) * 100;
//	}
//	else if (joystick.x_pos > (joystick.x_centre + TOLERANCE))
//	{
//		joystick.x_percentage = (joystick.x_pos / LEFT_MAX) * 100;
//	}
//	else
//	{
//		joystick.x_percentage = 0;
//	}
//
//	if (joystick.y_pos < (joystick.y_centre - TOLERANCE))
//	{
//		joystick.y_percentage = (UP_MAX / joystick.y_pos) * 100;
//	}
//	else if (joystick.y_pos > (joystick.y_centre + TOLERANCE))
//	{
//		joystick.y_percentage = (joystick.y_pos / DOWN_MAX) * 100;
//	} else
//	{
//		joystick.y_percentage = 0;
//	}

	uint16_t space_left = LEFT_MAX - joystick.x_centre;
	uint16_t space_right = joystick.x_centre - RIGHT_MAX;
	joystick.x_percentage = 0;
	if (joystick.x_pos < (joystick.x_centre - TOLERANCE))
	{
		joystick.x_percentage = 100 * (joystick.x_centre - joystick.x_pos) / space_right;
	}
	else if (joystick.x_pos > (joystick.x_centre + TOLERANCE))
	{
		joystick.x_percentage = 100 * (joystick.x_pos - joystick.x_centre) / space_left;
	}

	uint16_t space_up = joystick.y_centre - UP_MAX;
	uint16_t space_down = DOWN_MAX - joystick.y_centre;
	joystick.y_percentage = 0;
	if (joystick.y_pos < (joystick.y_centre - TOLERANCE))
	{
		joystick.y_percentage = 100 * (joystick.y_centre - joystick.y_pos) / space_up;
	}
	else if (joystick.y_pos > (joystick.y_centre + TOLERANCE))
	{
		joystick.y_percentage = 100 * (joystick.y_pos - joystick.y_centre) / space_down;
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
	joystick_set_percentage();
	return joystick;
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}



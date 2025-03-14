/*
 * task_display.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "ssd1306.h"
#include "stdint.h"
#include "stdio.h"
#include "task_joystick.h"
#include "task_buttons.h"
#include "usart.h"
#include "tim.h"

#define FONT Font_7x10
#define COLOUR White

void display_init(void)
{
	ssd1306_Init();
	ssd1306_SetCursor(0, 0);
	//ssd1306_WriteString("Hello world!", Font_7x10, White);

}

void display_task_execute(bool transmit_enable, joystick_info_t joystick_info)
{
	char buffer_x[30];
	char buffer_y[30];


	snprintf(buffer_x, sizeof(buffer_x), "x: %4u D: %c ", joystick_info.x_pos, *joystick_info.x_direction);
	snprintf(buffer_y, sizeof(buffer_y), "y: %4u D: %c\r\n", joystick_info.y_pos, *joystick_info.y_direction);


	ssd1306_SetCursor(0, 0);
	ssd1306_WriteString(buffer_x, FONT, COLOUR);

	ssd1306_SetCursor(0, 11);
	ssd1306_WriteString(buffer_y, FONT, COLOUR);


	ssd1306_UpdateScreen();

	if (transmit_enable)
	{
		HAL_UART_Transmit(&huart2, (uint8_t*) buffer_x, sizeof(buffer_x), 100);
		HAL_UART_Transmit(&huart2, (uint8_t*) buffer_y, sizeof(buffer_y), 100);
	}

}

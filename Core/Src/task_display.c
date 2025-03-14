/*
 * task_display.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "ssd1306.h"
#include "stdint.h"
#include "stdio.h"
#include "task_joystick.h"
#include "task_buttons.h"
#include "usart.h"
#include "tim.h"

/* Program */
#define FONT Font_7x10
#define COLOUR White
#define CURSOR_ORIGIN_X 0
#define CURSOR_ORIGIN_Y 0
#define CURSOR_NEW_LINE_Y 11

void display_init(void) /* Program that initialises the display */
{
	ssd1306_Init();
	ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_ORIGIN_Y);
	//ssd1306_WriteString("Hello world!", Font_7x10, White);

}

void display_task_execute(bool transmit_enable, joystick_info_t joystick) /* Program that prints the position of x and y, its direction, and percentage in real time, also handles UART transmissions */
{
	char x_buffer[19];
	char y_buffer[20];

	snprintf(x_buffer, sizeof(x_buffer), "x:%4u D:%c P:%3u%% ", joystick.x_pos, *joystick.x_direction, joystick.x_percentage);
	snprintf(y_buffer, sizeof(x_buffer), "y:%4u D:%c P:%3u%%\r\n", joystick.y_pos, *joystick.y_direction, joystick.y_percentage);

	ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_ORIGIN_Y);
	ssd1306_WriteString(x_buffer, FONT, COLOUR);

	ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_NEW_LINE_Y);
	ssd1306_WriteString(y_buffer, FONT, COLOUR);

	ssd1306_UpdateScreen();

	if (transmit_enable)
	{
		HAL_UART_Transmit(&huart2, (uint8_t*) x_buffer, sizeof(x_buffer), HAL_MAX_DELAY);
		HAL_UART_Transmit(&huart2, (uint8_t*) y_buffer, sizeof(y_buffer), HAL_MAX_DELAY);
	}

}

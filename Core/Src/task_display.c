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

#define FONT Font_7x10
#define COLOUR White

void display_init(void)
{
	ssd1306_Init();
	ssd1306_SetCursor(0, 0);
	//ssd1306_WriteString("Hello world!", Font_7x10, White);

}

void display_task_execute(void)
{
	uint16_t pos_y = joystick_task_execute_return_x();
	uint16_t pos_x = joystick_task_execute_return_y();

	char buffer_x[32];
	char buffer_y[32];

	ssd1306_SetCursor(0, 0);
	snprintf(buffer_x, sizeof(buffer_x), "X: %4d", pos_x);
	ssd1306_WriteString(buffer_x, FONT, COLOUR);

	ssd1306_SetCursor(0, 11);
	snprintf(buffer_y, sizeof(buffer_y), "Y: %4d", pos_y);
	ssd1306_WriteString(buffer_y, FONT, COLOUR);

	ssd1306_UpdateScreen();
}

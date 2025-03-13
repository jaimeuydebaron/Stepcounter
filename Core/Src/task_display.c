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

#define FONT Font_11x18
#define COLOUR White


static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;

void display_init(void)
{
	ssd1306_Init();
	ssd1306_SetCursor(0, 0);
	//ssd1306_WriteString("Hello world!", Font_7x10, White);

}

void display_task_execute(uint32_t* inputADC)
{
	uint16_t pos_y = inputADC[0];
	uint16_t pos_x = inputADC[1];
	char buffer_x[20];
	char buffer_y[20];
	ssd1306_SetCursor(cursor_x, cursor_y);

	snprintf(buffer_x, sizeof(buffer_x), "Hello Pablo", pos_x);
	snprintf(buffer_y, sizeof(buffer_y), "\n%d", pos_y);

	ssd1306_WriteString(buffer_x, FONT, COLOUR);
	ssd1306_WriteString(buffer_y, FONT, COLOUR);
	ssd1306_UpdateScreen();
}

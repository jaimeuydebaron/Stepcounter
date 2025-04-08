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
#include "stdbool.h"
#include "usart.h"
#include "tim.h"
#include "app.h"
#include "state_machine.h"

/* Program */
#define FONT Font_7x10
#define COLOUR White
#define CURSOR_ORIGIN_X 0
#define CURSOR_ORIGIN_Y 0
#define CURSOR_NEW_LINE_Y 11
#define CURSOR_NEW_NEW_LINE_Y 21
static system_info_t system_info;

void display_init(void) /* Program that initialises the display */
{
	ssd1306_Init();
	ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_ORIGIN_Y);
	//ssd1306_WriteString("Hello world!", Font_7x10, White);

}

void display_task_execute(bool transmit_enable, joystick_info_t joystick) /* Program that prints the position of x and y, its direction, and percentage in real time, also handles UART transmissions */
{
	system_info = get_system_info();

	static char buffer_title[50];
	static char buffer_steps[50];
	static char buffer_goal[50];


	if (system_info.display_state == STATE_CURRENT_STEPS) {
		ssd1306_Fill(Black);
		snprintf(buffer_title, sizeof(buffer_title), "Current Steps     ");
		snprintf(buffer_steps, sizeof(buffer_steps), "%u", system_info.steps);


		if (system_info.step_goal_units == STEPS) {
			snprintf(buffer_steps, sizeof(buffer_steps), "%u", system_info.steps);
		} else if (system_info.step_goal_units == GOAL) {
			snprintf(buffer_steps, sizeof(buffer_steps), "%u / %u", system_info.steps, system_info.goal);
		}
		ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_ORIGIN_Y);
		ssd1306_WriteString(buffer_title, FONT, COLOUR);

		ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_NEW_LINE_Y);
		ssd1306_WriteString(buffer_steps, FONT, COLOUR);

	} else if (system_info.display_state == STATE_GOAL_PROGRESS) {
		ssd1306_Fill(Black);
		snprintf(buffer_title, sizeof(buffer_title), "Goal Progress    ");
		uint16_t percentage = (system_info.steps * 100) / system_info.goal;
		snprintf(buffer_goal, sizeof(buffer_goal), "%u%%", percentage);

		ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_ORIGIN_Y);
		ssd1306_WriteString(buffer_title, FONT, COLOUR);

		ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_NEW_LINE_Y);
		ssd1306_WriteString(buffer_goal, FONT, COLOUR);

	} else if (system_info.display_state == STATE_DISTANCE_TRAVELLED) {
		ssd1306_Fill(Black);
		snprintf(buffer_title, sizeof(buffer_title), "Distance Traveled");
		snprintf(buffer_steps, sizeof(buffer_steps), "%u", system_info.steps);


		if (system_info.dist_units == KM) {
			snprintf(buffer_steps, sizeof(buffer_steps), "%u KM", system_info.distance);
		} else if (system_info.dist_units == YD) {
			snprintf(buffer_steps, sizeof(buffer_steps), "%u YD", system_info.distance);
		}
		ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_ORIGIN_Y);
		ssd1306_WriteString(buffer_title, FONT, COLOUR);

		ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_NEW_LINE_Y);
		ssd1306_WriteString(buffer_steps, FONT, COLOUR);
	}


	ssd1306_UpdateScreen();

//	if (transmit_enable)
//	{
//		HAL_UART_Transmit(&huart2, (uint8_t*) x_buffer, sizeof(x_buffer), HAL_MAX_DELAY);
//		HAL_UART_Transmit(&huart2, (uint8_t*) y_buffer, sizeof(y_buffer), HAL_MAX_DELAY);
//	}

	/* Debug code*/
//	static char buffer_a[100];
//	static char buffer_b[50];
//	static char buffer_c[50];

//	if (system_info.current_state == STATE_NORMAL_OPERATION) {
//		snprintf(buffer_a, sizeof(buffer_a), "normal operation\n\r");
//	} else {
//		snprintf(buffer_a, sizeof(buffer_a), "testing         \n\r");;
//	}

//	if (system_info.display_state == STATE_GOAL_PROGRESS) {
//		snprintf(buffer_a, sizeof(buffer_a), "goal progress\n\r");
//	}
//	if (system_info.display_state == STATE_CURRENT_STEPS) {
//		snprintf(buffer_a, sizeof(buffer_a), "steps\n\r");
//	}
//	if (system_info.display_state == STATE_DISTANCE_TRAVELLED) {
//		snprintf(buffer_a, sizeof(buffer_a), "distance travelled\n\r");;
//	}

//	snprintf(buffer_b, sizeof(buffer_b), "%u steps\n\r", system_info.steps);
//	snprintf(buffer_c, sizeof(buffer_c), "%u goal\n\r", system_info.goal);
//	HAL_UART_Transmit(&huart2, (uint8_t*) buffer_a, sizeof(buffer_a), HAL_MAX_DELAY);
//	HAL_UART_Transmit(&huart2, (uint8_t*) buffer_b, sizeof(buffer_b), HAL_MAX_DELAY);
//	HAL_UART_Transmit(&huart2, (uint8_t*) buffer_c, sizeof(buffer_c), HAL_MAX_DELAY);
}



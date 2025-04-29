/*
 * task_display.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */

// HAL layer includes
#include "stdio.h"
#include "ssd1306_conf.h"
#include "ssd1306_fonts.h"
#include "ssd1306.h"
#include "usart.h"
#include "app.h"

/* Program */

// Font settings for display
#define FONT Font_7x10
#define COLOUR White

// Cursor for writing to display
#define CURSOR_ORIGIN_X 0
#define CURSOR_ORIGIN_Y 0
#define CURSOR_NEW_LINE_Y 11
#define CURSOR_NEW_NEW_LINE_Y 21

// Buffer size
#define BUFFER_SIZE 50

// Scales for unit conversion
#define STEP_TO_DISTANCE 0.9
#define METER_TO_KILOMETRE 1000
#define METER_TO_YARD 1.0936133
#define PERCENT_SCALE 100

// Alternate units for display
static uint16_t percentage;
static uint16_t yards;

// Declare title and information buffers
static char buffer_title[BUFFER_SIZE];
static char buffer_info[BUFFER_SIZE];

// Numbers for unit conversion
static uint16_t kilometres;
static uint32_t metres;

// Initialize display
void display_init(void)
{
	ssd1306_Init();
}

// Handles current steps output and different units
void current_steps_display(void)
{
	system_info_t system_info = get_system_info();
	ssd1306_Fill(Black);
	snprintf(buffer_title, sizeof(buffer_title), "Current Steps");
	switch (system_info.step_goal_units) {
	case STEPS:
		snprintf(buffer_info, sizeof(buffer_info), "%u Steps", system_info.steps);
	break;
	case GOAL:
		percentage = (system_info.steps * PERCENT_SCALE) / system_info.saved_goal;
		snprintf(buffer_info, sizeof(buffer_info), "%u%%", percentage);
	break;
	default:
	break;
	}
}

// Handles goal progress output and different units
void goal_progress_display(void)
{
	system_info_t system_info = get_system_info();
	ssd1306_Fill(Black);
	switch (system_info.goal_state) {
	case GOAL_NORMAL:
		snprintf(buffer_title, sizeof(buffer_title), "Goal Progress");
		percentage = (system_info.steps * PERCENT_SCALE) / system_info.saved_goal;
		snprintf(buffer_info, sizeof(buffer_info), "%u%%", percentage);
	break;
	case GOAL_SET:
		snprintf(buffer_title, sizeof(buffer_title), "Set Your Goal !!");

		static char buffer_info_extra[BUFFER_SIZE];
		snprintf(buffer_info_extra, sizeof(buffer_info_extra), "New Goal: %u", system_info.displayed_goal);

		snprintf(buffer_info, sizeof(buffer_info), "Old Goal: %u", system_info.saved_goal);
		ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_NEW_NEW_LINE_Y);
		ssd1306_WriteString(buffer_info_extra, FONT, COLOUR);
	break;
	default:
	break;
	}
}

// Handles distance travelled output and different units
void distance_travelled_display(void)
{
	system_info_t system_info = get_system_info();
	ssd1306_Fill(Black);
	snprintf(buffer_title, sizeof(buffer_title), "Distance Travelled");
	metres = system_info.steps * STEP_TO_DISTANCE;
	kilometres = metres / METER_TO_KILOMETRE;
	switch (system_info.dist_units) {
	case KM:
		snprintf(buffer_info, sizeof(buffer_info), "%u.%02lu KM", kilometres, (metres - kilometres * METER_TO_KILOMETRE) * 100 / METER_TO_KILOMETRE);
	break;
	case YD:
		yards = metres * METER_TO_YARD;
		snprintf(buffer_info, sizeof(buffer_info), "%u YD", yards);
	break;
	default:
	break;
	}
}

// Switch between each output depending on system_info
void display_task_execute(void)
{
	system_info_t system_info = get_system_info();
	switch (system_info.display_state) {
	case STATE_CURRENT_STEPS:
		current_steps_display();
	break;
	case STATE_GOAL_PROGRESS:
		goal_progress_display();
	break;
	case STATE_DISTANCE_TRAVELLED:
		distance_travelled_display();
	break;
	default:
	break;
	}
	ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_ORIGIN_Y);
	ssd1306_WriteString(buffer_title, FONT, COLOUR);
	ssd1306_SetCursor(CURSOR_ORIGIN_X, CURSOR_NEW_LINE_Y);
	ssd1306_WriteString(buffer_info, FONT, COLOUR);
	ssd1306_UpdateScreen();

//	Program for debugging with TeraTerm
//	static char buffer_a[50];
//
//	switch (system_info.display_state) {
//		case STATE_CURRENT_STEPS:
//			snprintf(buffer_a, sizeof(buffer_a), "current steps");
//		break;
//		case STATE_GOAL_PROGRESS:
//			snprintf(buffer_a, sizeof(buffer_a), "goal progress\n\r");
//		break;
//		case STATE_DISTANCE_TRAVELLED:
//			snprintf(buffer_a, sizeof(buffer_a), "distance travelled\n\r");
//		break;
//
//	}
//	HAL_UART_Transmit(&huart2, (uint8_t*) buffer_a, sizeof(buffer_a), HAL_MAX_DELAY);
}

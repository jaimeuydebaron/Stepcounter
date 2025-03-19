/*
 * app.c
 *
 *  Created on: Mar 7, 2025
 *      Author: juy13
 */
/* Includes -----------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "stdint.h"

/* Private includes ---------------------------------------------------------*/
#include "rgb.h"
#include "buttons.h"
#include "adc.h"
#include "task_blinky.h"
#include "task_buttons.h"
#include "task_joystick.h"
#include "task_display.h"
#include "task_pwm.h"

/* Private definitions ------------------------------------------------------*/
#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

#define BLINKY_FREQUENCY_HZ 2
#define BUTTON_TASK_FREQUENCY_HZ 67
#define JOYSTICK_TASK_FREQUENCY_HZ 67
#define DISPLAY_TASK_FREQUENCY_HZ 4

#define BLINKY_PERIOD_TICKS (TICK_FREQUENCY_HZ/BLINKY_FREQUENCY_HZ)
#define BUTTON_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_TASK_FREQUENCY_HZ)
#define JOYSTICK_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/JOYSTICK_TASK_FREQUENCY_HZ)
#define DISPLAY_TASK_PERIOD_TICKS (TICK_FREQUENCY_HZ/DISPLAY_TASK_FREQUENCY_HZ)

static uint32_t blinkyNextRun = 0;
static uint32_t buttonTaskNextRun = 0; // For differential scheduling
static uint32_t joystickTaskNextRun = 0;
static uint32_t displayTaskNextRun = 0;
static joystick_info_t joystick;
static bool transmit_enable = true;

void app_main(void) /* Differential scheduler to call tasks at different frequencies */
{
	rgb_led_all_off(); // Turn off all DS LEDs before program run
	blinkyNextRun = HAL_GetTick() + BLINKY_PERIOD_TICKS;
	buttonTaskNextRun = HAL_GetTick() + BUTTON_TASK_PERIOD_TICKS;
	joystickTaskNextRun = HAL_GetTick() + JOYSTICK_TASK_PERIOD_TICKS;
	displayTaskNextRun = HAL_GetTick() + DISPLAY_TASK_PERIOD_TICKS;
	pwm_init();
	display_init();

	while (1)
	{
		uint32_t ticks = HAL_GetTick();

		if (ticks > blinkyNextRun)
		{
			blinky_task_execute();
			blinkyNextRun += BLINKY_PERIOD_TICKS;
		}
		if (ticks > buttonTaskNextRun)
		{
			transmit_enable = button_task_execute(transmit_enable);
			buttonTaskNextRun += BUTTON_TASK_PERIOD_TICKS;
		}
		if (ticks > joystickTaskNextRun)
		{
			joystick = joystick_task_execute();
			joystickTaskNextRun += JOYSTICK_TASK_PERIOD_TICKS;
		}
		if (ticks > displayTaskNextRun)
		{
			display_task_execute(transmit_enable, joystick);
			displayTaskNextRun += DISPLAY_TASK_PERIOD_TICKS;
		}
	}
}

/* Lab 2 Code below */
//void app_main(void)
//{
//	rgb_colour_all_on();
//
//	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11))
//	{
//		rgb_led_on(RGB_UP);
//	}
//	else
//	{
//		rgb_led_off(RGB_UP);
//	}
//	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_1))
//	{
//		rgb_led_on(RGB_DOWN);
//	}
//	else
//	{
//		rgb_led_off(RGB_DOWN);
//	}
//	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_10))
//	{
//		rgb_led_on(RGB_RIGHT);
//	}
//	else
//	{
//		rgb_led_off(RGB_RIGHT);
//	}
//	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13))
//	{
//		rgb_led_off(RGB_LEFT);
//	}
//	else
//	{
//		rgb_led_on(RGB_LEFT);
//	}
//}

/* Lab 3 part 3 Code below */
//void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
//{
//	static int count = 0;
//	if (GPIO_Pin & GPIO_PIN_10)
//	{
//		count++;
//		rgb_led_toggle(RGB_RIGHT);
//	}
//}

/* Lab 3 part 4 Code (Lab 2 Code using buttons.c) */
//void app_main(void) // Works with a 15 ms update feature
//{
//	rgb_colour_all_on();
//
//	if (buttons_checkButton(UP) == PUSHED)
//	{
//		rgb_led_toggle(RGB_UP);
//	}
//	if (buttons_checkButton(DOWN) == PUSHED)
//	{
//		rgb_led_toggle(RGB_DOWN);
//	}
//	if (buttons_checkButton(RIGHT) == PUSHED)
//	{
//		rgb_led_toggle(RGB_RIGHT);
//	}
//	if (buttons_checkButton(LEFT) == PUSHED)
//	{
//		rgb_led_toggle(RGB_LEFT);
//	}
//}

/* Lab 3 part 5 and 6 Code */

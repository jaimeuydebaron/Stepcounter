/*
 * task_buttons.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */

// System includes
#include "stdio.h"

// HAL layer includes
#include "app.h"
#include "rgb.h"
#include "buttons.h"
#include "main.h"
#include "task_pwm.h"

// Defines for button control and threshold values
#define STEP_INCREMENT 80                // Steps to increment when UP button is pressed
#define DOUBLE_TAP_THRESHOLD 67         // Threshold to trigger double tap action

// Static variables for button press management
static uint8_t double_tap_count = 135; // Counter for double tap detection
static bool just_switched_to_testing = false;  // Flag to indicate if system just switched to testing state
static uint32_t just_switched_tick = 0; // Timestamp when the system switched to testing

// Static variables for state management
static main_state_t prev_main_state;    // Previous state of the system
static main_state_t current_main_state; // Current state of the system

// Static variable for step tracking
static uint32_t steps;
static int32_t current_steps; // Tracks the number of steps incremented by UP button presses

// Switches to the testing state if a double tap is detected and updates the system state
void switch_to_testing(void)
{
    system_info_t system_info = get_system_info();
    current_steps = system_info.steps;
    if (double_tap_count <= DOUBLE_TAP_THRESHOLD && !just_switched_to_testing && system_info.goal_state != GOAL_SET) {
        if (system_info.current_state == STATE_TESTING) {
            current_main_state = prev_main_state;
        } else {
            prev_main_state = system_info.current_state;
            current_main_state = STATE_TESTING;
            if (system_info.steps > system_info.saved_goal) {
            	current_steps = system_info.saved_goal;
            	set_system_info_steps(system_info.saved_goal);
            }
        }
        set_system_info_current_state(current_main_state);
        just_switched_to_testing = true;
        just_switched_tick = HAL_GetTick();
    }
    double_tap_count = 0;
    if (HAL_GetTick() - just_switched_tick > 500) {
        just_switched_to_testing = false;
    }
}

// Checks button presses and performs respective actions (increment steps, switch states, etc.)
void check_buttons(void)
{
	system_info_t system_info = get_system_info();
    if (buttons_checkButton(UP) == PUSHED) {
//        pwm_task();
        if (system_info.current_state == STATE_NORMAL_OPERATION && system_info.goal_state == GOAL_NORMAL) {
        	steps = system_info.steps;
        	steps += STEP_INCREMENT;
        	set_system_info_steps(steps); // Add 80 steps every time button up is pressed
        }
    }
    if (buttons_checkButton(DOWN) == PUSHED) {
        rgb_led_toggle(RGB_DOWN);
        switch_to_testing();
    }
    if (buttons_checkButton(RIGHT) == PUSHED) {
        rgb_led_toggle(RGB_RIGHT);
    }
    if (buttons_checkButton(LEFT) == PUSHED) {
        rgb_led_toggle(RGB_LEFT);
    }
}

// Updates button states, handles LED colors, and manages double tap count
void button_task_execute(void)
{
    buttons_update();
    rgb_colour_all_on();
    double_tap_count++;
    check_buttons();
}

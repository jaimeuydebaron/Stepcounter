/*
 * task_joystick.c
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

/* Include statements */

// System includes
#include "stdlib.h" // For abs function

// HAL layer includes
#include "app.h"
#include "adc.h"
#include "pwm.h"
#include "buttons.h"

// Written module includes
#include "task_joystick.h"

/* Program */

// Joystick Center Calibration and Tolerance
#define JOYSTICK_TOLERANCE 400
#define X_CENTRE 2280
#define Y_CENTRE 2290

// Joystick Movement Bounds
#define RIGHT_MAX 485
#define LEFT_MAX 4095
#define UP_MAX 340
#define DOWN_MAX 4095

// Potentiometer Movement Bounds
#define POTENTIOMETER_MAX 4095
#define POTENTIOMETER_MIN 195

// Joystick Movement Space Calculations
#define SPACE_LEFT abs(LEFT_MAX - X_CENTRE)
#define SPACE_RIGHT abs(X_CENTRE - LEFT_MAX)
#define SPACE_UP abs(Y_CENTRE - UP_MAX)
#define SPACE_DOWN abs(DOWN_MAX - Y_CENTRE)

// Percentage Scaling Constants
#define PERCENT_SCALER 100
#define PERCENT_RESET 0

// Testing State Step Change Parameters
#define TEST_CHANGE_STEPS_SCALER 0.01

// Goal Adjustment Thresholds
#define JOYSTICK_TRIGGER_THRESHOLD 55
#define GOAL_CHANGE_THRESHOLD 50
#define HALF_GOAL_CHANGE_THRESHOLD 25

// Buzzer Feedback Constants
#define BUZZER_DURATION 1500
#define BUZZER_HALF_DUTY 50

// Goal Limit Definitions
#define MAX_GOAL 15000
#define MIN_GOAL 500
#define MAX_GOAL_THRESHOLD 200
#define MIN_GOAL_THRESHOLD 100

// Joystick Hold/Press Time Thresholds
#define JOYSTICK_HOLD_THRESHOLD 1000
#define JOYSTICK_PRESS_THRESHOLD 10

// ADC and Joystick Position Data (used in joystick_get_pos)
static uint16_t raw_adc[3];
static joystick_info_t joystick;

// Goal Value from Potentiometer (used in change_goal)
static uint16_t potentiometer;
static uint16_t new_goal;

// Joystick Screen & Unit Switching Flags (used in change_screen, change_units)
static bool just_switched_screen = false;
static bool just_switched_unit = false;
static bool moved_left;
static bool moved_right;

// Steps Control Variables (used in testing_add_steps, testing_subtract_steps)
static int32_t current_steps;

// Display and Unit State Variables (used in change_screen, change_units)
static display_state_t current_display_state = STATE_CURRENT_STEPS;
static dist_units_t current_dist_units;
static step_goal_units_t current_goal_units;

// Goal Setting State Variables (used in switch_to_goal_setting)
static goal_state_t current_goal_state;
static uint32_t start_tick;
static bool switch_goal = false;
static bool save_goal = false;
static bool toggle_counter = false;
static uint16_t old_goal;
static display_state_t prev_display_state;
static uint32_t duration;

// Buzzer Logic State (used in play_buzzer)
static bool goal_reached = false;
static bool buzzer_played = false;
static uint32_t buzzer_count;

// Initialize joystick struct
void joystick_init(void)
{
    joystick.x_pos = X_CENTRE;
    joystick.y_pos = Y_CENTRE;
    joystick.x_percentage = PERCENT_RESET;
    joystick.y_percentage = PERCENT_RESET;

    raw_adc[1] = Y_CENTRE;
    raw_adc[2] = X_CENTRE;
}

joystick_info_t get_joystick_info(void)
{
	return joystick;
}

// Reads joystick and potentiometer ADC values and updates their positions
void joystick_get_pos(void)
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)raw_adc, 3);
	potentiometer = raw_adc[0];
	joystick.y_pos = raw_adc[1];
	joystick.x_pos = raw_adc[2];
}

// Increases step count during testing based on joystick Y-axis movement
void testing_add_steps(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	system_info_steps_t system_info_steps = get_system_info_steps();
	system_info_goal_t system_info_goal = get_system_info_goal();
	if (system_info_states.current_state == STATE_TESTING && system_info_steps.steps <= system_info_goal.saved_goal && system_info_states.goal_state == GOAL_NORMAL) {
		current_steps = system_info_steps.steps;
		current_steps += (joystick.y_percentage / 100.0f) * (system_info_goal.saved_goal * 0.01f);
		if (current_steps >= system_info_goal.saved_goal) {
			current_steps = system_info_goal.saved_goal;
		}
		set_system_info_steps(current_steps);
	}
}

// Decreases step count during testing based on joystick Y-axis movement
void testing_subtract_steps(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	system_info_steps_t system_info_steps = get_system_info_steps();
	system_info_goal_t system_info_goal = get_system_info_goal();
	if (system_info_states.current_state == STATE_TESTING && system_info_steps.steps >= 0 && system_info_states.goal_state == GOAL_NORMAL) {
		current_steps = system_info_steps.steps;
		current_steps -= (joystick.y_percentage / 100.0f) * (system_info_goal.saved_goal * 0.01f);
		if (current_steps <= 0) {
			current_steps = 0;
		}
		set_system_info_steps(current_steps);
	}
}

// Converts raw joystick X/Y positions to percentage values and triggers step changes
void joystick_set_percentage(void)
{
	joystick.x_percentage = PERCENT_RESET;
	if (joystick.x_pos < (X_CENTRE - JOYSTICK_TOLERANCE)) {
		joystick.x_percentage = PERCENT_SCALER * (X_CENTRE - joystick.x_pos) / SPACE_RIGHT;
	} else if (joystick.x_pos > (X_CENTRE + JOYSTICK_TOLERANCE)) {
		joystick.x_percentage = PERCENT_SCALER * (joystick.x_pos - X_CENTRE) / SPACE_LEFT;
	}
	joystick.y_percentage = PERCENT_RESET;
	if (joystick.y_pos < (Y_CENTRE - JOYSTICK_TOLERANCE)) {
		joystick.y_percentage = PERCENT_SCALER * (Y_CENTRE - joystick.y_pos) / SPACE_UP;
		testing_add_steps();
	} else if (joystick.y_pos > (Y_CENTRE + JOYSTICK_TOLERANCE)) {
		joystick.y_percentage = PERCENT_SCALER * (joystick.y_pos - Y_CENTRE) / SPACE_DOWN;
		testing_subtract_steps();
	}
}

// Switch-case to change the screens
void screen_change_handler(system_info_states_t system_info_states)
{
	switch (system_info_states.display_state) {
		case STATE_CURRENT_STEPS:
			current_display_state = moved_left ? STATE_GOAL_PROGRESS : STATE_DISTANCE_TRAVELLED;
			prev_display_state = STATE_CURRENT_STEPS;
			break;
		case STATE_GOAL_PROGRESS:
			current_display_state = moved_left ? STATE_DISTANCE_TRAVELLED : STATE_CURRENT_STEPS;
			prev_display_state = STATE_GOAL_PROGRESS;
			break;
		case STATE_DISTANCE_TRAVELLED:
			current_display_state = moved_left ? STATE_CURRENT_STEPS : STATE_GOAL_PROGRESS;
			prev_display_state = STATE_DISTANCE_TRAVELLED;
			break;
		default:
			break;
	}
}

// Determines whether a screen change is required
void detect_change_screen(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	if (!just_switched_screen && system_info_states.goal_state == GOAL_NORMAL) {
		moved_left  = joystick.x_pos < (X_CENTRE - JOYSTICK_TOLERANCE);
		moved_right = joystick.x_pos > (X_CENTRE + JOYSTICK_TOLERANCE);
		if (moved_left || moved_right) {
			screen_change_handler(system_info_states);
			just_switched_screen = true;
		}
		set_system_info_display(current_display_state);
	}
	if (joystick.x_pos <= X_CENTRE + JOYSTICK_TOLERANCE && joystick.x_pos >= X_CENTRE - JOYSTICK_TOLERANCE) {
		just_switched_screen = false;
	}
}

// Toggles between goal and distance units (e.g., STEPS <-> GOAL, KM <-> YD)
void change_units(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	system_info_units_t system_info_units = get_system_info_units();
	if (joystick.y_pos < (Y_CENTRE - JOYSTICK_TOLERANCE) && !just_switched_unit && system_info_states.current_state == STATE_NORMAL_OPERATION) {
		if (system_info_states.display_state == STATE_CURRENT_STEPS) {
			current_goal_units = (system_info_units.step_goal_units == STEPS) ? GOAL : STEPS;
			set_system_info_step_goal_units(current_goal_units);
			just_switched_unit = true;
		}
		if (system_info_states.display_state == STATE_DISTANCE_TRAVELLED) {
			current_dist_units = (system_info_units.dist_units == KM) ? YD : KM;
			set_system_info_step_dist_units(current_dist_units);
			just_switched_unit = true;
		}
	}
	if (joystick.y_pos <= Y_CENTRE + JOYSTICK_TOLERANCE && joystick.y_pos >= Y_CENTRE - JOYSTICK_TOLERANCE) {
		just_switched_unit = false;
	}
}

// Detects long press of joystick button to switch between goal states (NORMAL <-> SET)
void handle_goal_toggle(system_info_states_t system_info_states)
{
	system_info_goal_t system_info_goal = get_system_info_goal();
	old_goal = system_info_goal.saved_goal;

	switch (buttons_checkButton(JOYSTICK)) {
	case PUSHED:
		if (!toggle_counter) {
			start_tick = HAL_GetTick();  // Start timing on press
			toggle_counter = true;
		}
		break;
	case RELEASED:
		toggle_counter = false;
		duration = HAL_GetTick() - start_tick;  // Update duration on release
		if (duration < JOYSTICK_HOLD_THRESHOLD) {  // Quick press
			if (system_info_states.goal_state == GOAL_SET) {
				switch_goal = !switch_goal;
			}
			save_goal = false;
		}
		break;
	case NO_CHANGE:
	default:
		if (toggle_counter) {
			duration = HAL_GetTick() - start_tick;
			if (duration >= JOYSTICK_HOLD_THRESHOLD) {  // Long press
				switch_goal = !switch_goal;
				save_goal = (system_info_states.goal_state == GOAL_SET);
				toggle_counter = false;
			}
		}
		break;
	}
	current_goal_state = switch_goal ? GOAL_SET : GOAL_NORMAL;
	if (save_goal) {
		set_system_info_saved_goal(system_info_goal.displayed_goal);
	} else {
		set_system_info_saved_goal(old_goal);
	}
}

// Reset the goal state
void reset_goal_state(void)
{
	toggle_counter = false;
	switch (buttons_checkButton(JOYSTICK)) {
	default:
		set_system_info_goal_state(GOAL_NORMAL);
		break;
	}
}

// Switch between goal setting and goal progress
void switch_to_goal_setting(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	if (system_info_states.display_state == STATE_GOAL_PROGRESS) {
		handle_goal_toggle(system_info_states);
	} else {
		reset_goal_state();
	}
	set_system_info_goal_state(current_goal_state);
}


// Updates the goal value from the potentiometer input when in GOAL_SET state
void change_goal(void)
{
	system_info_states_t system_info_states = get_system_info_states();
	system_info_goal_t system_info_goal = get_system_info_goal();
	if ((system_info_states.display_state == STATE_GOAL_PROGRESS) && (system_info_states.goal_state == GOAL_SET)) {
		float pot_normalized = (float)(potentiometer - POTENTIOMETER_MIN) / (POTENTIOMETER_MAX - POTENTIOMETER_MIN);
		uint16_t mapped_goal = MIN_GOAL + (uint16_t)(pot_normalized * (MAX_GOAL - MIN_GOAL));
		new_goal = (mapped_goal + HALF_GOAL_CHANGE_THRESHOLD) / GOAL_CHANGE_THRESHOLD * GOAL_CHANGE_THRESHOLD;
		if (new_goal > MAX_GOAL) new_goal = MAX_GOAL;
		if (new_goal < MIN_GOAL) new_goal = MIN_GOAL;
		if (abs(new_goal - system_info_goal.displayed_goal) > GOAL_CHANGE_THRESHOLD) {
			set_system_info_displayed_goal(new_goal);
		}
	}
}

// Plays buzzer when goal is reached and ensures it only plays once
void play_buzzer(void)
{
	static int16_t last_step;
	system_info_goal_t system_info_goal = get_system_info_goal();
	system_info_steps_t system_info_steps = get_system_info_steps();
	if (system_info_steps.steps == system_info_goal.saved_goal || (system_info_steps.steps > system_info_goal.saved_goal && last_step < system_info_goal.saved_goal)) {
		goal_reached = true;
	} else {
		goal_reached = false;
		buzzer_played = false;
	}
	if (goal_reached && !buzzer_played) {
		buzzer_count = HAL_GetTick();
		pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, BUZZER_HALF_DUTY);
		buzzer_played = true;
	}
	if (HAL_GetTick() - buzzer_count >= BUZZER_DURATION) {
		pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, 0);
	}
	last_step = system_info_steps.steps;
}

// Main joystick task handler; updates all joystick-related logic each cycle
void joystick_task_execute(void)
{
	joystick_get_pos();
	joystick_set_percentage();
	detect_change_screen();
	change_units();
	switch_to_goal_setting();
	change_goal();
	play_buzzer();
}

// ADC conversion complete callback
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{

}

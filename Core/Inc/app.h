/*
 * app.h
 *
 *  Created on: Mar 7, 2025
 *      Author: juy13
 */

#ifndef INC_APP_H_
#define INC_APP_H_
#include "stdint.h"
#include "stdbool.h"

typedef enum {
	STATE_NORMAL_OPERATION,
	STATE_TESTING,
} main_state_t;


typedef enum {
	STATE_CURRENT_STEPS,
	STATE_GOAL_PROGRESS,
	STATE_DISTANCE_TRAVELLED,
} display_state_t;

typedef enum {
	STEPS,
	GOAL,
} step_goal_units_t;

typedef enum {
	GOAL_NORMAL,
	GOAL_SET,
} goal_state_t;

typedef enum {
	KM,
	YD,
} dist_units_t;

typedef struct {
	main_state_t prev_state;
	main_state_t current_state;
	display_state_t display_state;
	goal_state_t goal_state;
} system_info_states_t;

typedef struct {
	step_goal_units_t step_goal_units;
	dist_units_t dist_units;
} system_info_units_t;

typedef struct {
    int16_t steps;
    uint16_t distance;
} system_info_steps_t;

typedef struct {
    uint16_t displayed_goal;
    uint16_t saved_goal;
} system_info_goal_t;

void app_main(void);

system_info_states_t get_system_info_states(void);

system_info_units_t get_system_info_units(void);

system_info_steps_t get_system_info_steps(void);

system_info_goal_t get_system_info_goal(void);

void system_info_init(void);

void set_system_info_display(display_state_t current_display_state);

void set_system_info_current_state(main_state_t current_main_state);

void set_system_info_prev_state(main_state_t prev_main_state);

void set_system_info_goal_state(goal_state_t current_goal_state);

void set_system_info_step_goal_units(step_goal_units_t current_goal_units);

void set_system_info_step_dist_units(dist_units_t current_dist_units);

void set_system_info_steps(int16_t current_steps);

void set_system_info_distance(uint16_t current_distance);

void set_system_info_displayed_goal(uint16_t current_displayed_goal);

void set_system_info_saved_goal(uint16_t current_saved_goal);


#endif /* INC_APP_H_ */

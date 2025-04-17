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
	step_goal_units_t step_goal_units;
	goal_state_t goal_state;
	dist_units_t dist_units;
    int16_t steps;
    uint16_t distance;
    uint16_t goal;
    uint16_t temp_count;
} system_info_t;

void app_main(void);
system_info_t get_system_info(void);
void system_info_init(void);

extern system_info_t system_info;



#endif /* INC_APP_H_ */

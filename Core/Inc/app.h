/*
 * app.h
 *
 *  Created on: Mar 7, 2025
 *      Author: juy13
 */

#ifndef INC_APP_H_
#define INC_APP_H_
#include "stdint.h"
#include "state_machine.h"
#include "stdbool.h"

typedef struct {
	main_state_t prev_state;
	main_state_t current_state;
	display_state_t display_state;
	step_goal_units_t step_goal_units;
	goal_state_t goal_state;
	dist_units_t dist_units;
    uint16_t steps;
    uint16_t distance;
    uint16_t goal;
    uint16_t temp_count;
} system_info_t;

void app_main(void);
system_info_t get_system_info(void);
//void blinky_task_execute(void);
//void button_task_execute(void);
//void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);
void system_info_init(void);



#endif /* INC_APP_H_ */

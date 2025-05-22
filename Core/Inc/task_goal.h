/*
 * task_goal.h
 *
 *  Created on: May 21, 2025
 *      Author: User
 */

#ifndef INC_TASK_GOAL_H_
#define INC_TASK_GOAL_H_

void handle_goal_toggle(system_info_states_t system_info_states);

void reset_goal_state(void);

void switch_to_goal_setting(void);

void change_goal(uint16_t potentiometer);

#endif /* INC_TASK_GOAL_H_ */

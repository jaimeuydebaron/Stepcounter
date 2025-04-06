/*
 * state_machine.h
 *
 *  Created on: Apr 6, 2025
 *      Author: juy13
 */

#ifndef INC_STATE_MACHINE_H_
#define INC_STATE_MACHINE_H_

typedef enum {
	STATE_NORMAL_OPERATION,
	STATE_TESTING,
} main_state;

typedef enum {
	STATE_CURRENT_STEPS,
	STATE_GOAL_PROGRESS,
	STATE_DISTANCE_TRAVELLED,
} display_state;

void main_state_switcher(void);
void main_state_switcher(void);


#endif /* INC_STATE_MACHINE_H_ */

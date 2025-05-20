/*
 * task_buttons.h
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

#ifndef INC_TASK_BUTTONS_H_
#define INC_TASK_BUTTONS_H_

#include "stdbool.h"
#include "app.h"

bool get_usart_toggle(void);

void switch_to_testing(void);
void switch_to_goal_setting(void);
void button_task_execute(void);

#endif /* INC_TASK_BUTTONS_H_ */

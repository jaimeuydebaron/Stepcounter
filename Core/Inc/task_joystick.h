/*
 * task_joystick.h
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

#ifndef SRC_TASK_JOYSTICK_H_
#define SRC_TASK_JOYSTICK_H_

uint16_t joystick_task_execute(void);
uint16_t joystick_task_execute_return_x(void);
uint16_t joystick_task_execute_return_y(void);
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);

#endif /* SRC_TASK_JOYSTICK_H_ */

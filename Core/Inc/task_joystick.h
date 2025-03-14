/*
 * task_joystick.h
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

#ifndef SRC_TASK_JOYSTICK_H_
#define SRC_TASK_JOYSTICK_H_

typedef struct {
    uint16_t x_pos;
    uint16_t y_pos;
    uint16_t x_centre;
    uint16_t y_centre;
    char* x_direction;
    char* y_direction;
    float x_percentage;
    float y_percentage;
} joystick_info_t;

joystick_info_t joystick_task_execute(void);
void joystick_set_pos(void);
void joystick_set_direction(void);
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);

#endif /* SRC_TASK_JOYSTICK_H_ */

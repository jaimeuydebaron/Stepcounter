/*
 * task_joystick.h
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

#ifndef SRC_TASK_JOYSTICK_H_
#define SRC_TASK_JOYSTICK_H_
#include "app.h"

typedef struct {
    uint16_t x_pos;
    uint16_t y_pos;
    uint16_t x_centre;
    uint16_t y_centre;
    char x_direction[6];
    char y_direction[6];
    uint16_t x_percentage;
    uint16_t y_percentage;
} joystick_info_t;


void joystick_get_pos(void);

void testing_add_steps(void);

void testing_subtract_steps(void);

void joystick_set_percentage(void);

void change_screen(void);

void change_units(void);

void change_goal(void);

void play_buzzer(void);

system_info_t joystick_task_execute(void);

joystick_info_t get_joystick_info(void);

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);


#endif /* SRC_TASK_JOYSTICK_H_ */

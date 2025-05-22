/*
 * task_joystick.h
 *
 *  Created on: Mar 13, 2025
 *      Author: juy13
 */

#ifndef SRC_TASK_JOYSTICK_H_
#define SRC_TASK_JOYSTICK_H_
#include "adc.h"

typedef struct {
    uint16_t x_pos;
    uint16_t y_pos;
    uint16_t x_percentage;
    uint16_t y_percentage;
} joystick_info_t;

void joystick_init(void);

joystick_info_t get_joystick_info(void);

void joystick_get_pos(void);

void joystick_set_percentage(void);

void screen_change_handler(system_info_states_t system_info_states);

void detect_change_screen(void);

void change_units(void);

void joystick_task_execute(void);

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);

#endif /* SRC_TASK_JOYSTICK_H_ */

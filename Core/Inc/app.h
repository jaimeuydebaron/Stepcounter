/*
 * app.h
 *
 *  Created on: Mar 7, 2025
 *      Author: juy13
 */

#ifndef INC_APP_H_
#define INC_APP_H_

void app_main(void);
void blinky_task_execute(void);
void button_task_execute(void);
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);

#endif /* INC_APP_H_ */

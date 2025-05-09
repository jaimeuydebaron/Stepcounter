/*
 * task_imu.c
 *
 *  Created on: May 8, 2025
 *      Author: juy13
 */


#include "task_imu.h"
#include "imu_lsm6ds.h"
#include "usart.h"
#include "stdio.h"

void imu_init(void) {
	// Enable accelerometer with high performance
	imu_lsm6ds_write_byte(CTRL1_XL, CTRL1_XL_HIGH_PERFORMANCE);
}

void imu_task_execute(void) {

	static char buffer_x[100];
	static char buffer_y[100];
	static char buffer_z[100];
	//static char buffer[300];

	uint8_t acc_x_low = imu_lsm6ds_read_byte(OUTX_L_XL);
	uint8_t acc_x_high = imu_lsm6ds_read_byte(OUTX_H_XL);

	uint8_t acc_y_low = imu_lsm6ds_read_byte(OUTY_L_XL);
	uint8_t acc_y_high = imu_lsm6ds_read_byte(OUTY_H_XL);

	uint8_t acc_z_low = imu_lsm6ds_read_byte(OUTZ_L_XL);
	uint8_t acc_z_high = imu_lsm6ds_read_byte(OUTZ_H_XL);

	uint16_t acc_x = ((uint16_t)acc_x_high << 8) | acc_x_low;
	uint16_t acc_y = ((uint16_t)acc_y_high << 8) | acc_y_low;
	uint16_t acc_z = ((uint16_t)acc_z_high << 8) | acc_z_low;

//	snprintf(buffer, sizeof(buffer), "x: %u\r y: %u\r z: %u\r\n", acc_x, acc_y, acc_z);
//	HAL_UART_Transmit(&huart2, (uint8_t*) buffer, sizeof(buffer), 300);

	snprintf(buffer_x, sizeof(buffer_x), "x: %u\r\n", acc_x);
	snprintf(buffer_y, sizeof(buffer_y), "y: %u\r\n", acc_y);
	snprintf(buffer_z, sizeof(buffer_z), "z: %u\r\n", acc_z);
	HAL_UART_Transmit(&huart2, (uint8_t*) buffer_x, sizeof(buffer_x), 100);
	HAL_UART_Transmit(&huart2, (uint8_t*) buffer_y, sizeof(buffer_y), 100);
	HAL_UART_Transmit(&huart2, (uint8_t*) buffer_z, sizeof(buffer_z), 100);

}

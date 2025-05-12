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
#include "lp_filter.h"
#include "peak_detection.h"

#define BUFFER_SIZE 100


static avg_t averages;
static int steps;
static int32_t accel;



void imu_init(void) {
	// Enable accelerometer with high performance
	imu_lsm6ds_write_byte(CTRL1_XL, CTRL1_XL_HIGH_PERFORMANCE);
}

void imu_task_execute(void) {

	static char buffer_x[BUFFER_SIZE];
//	static char buffer_y[BUFFER_SIZE];
//	static char buffer_z[BUFFER_SIZE];


	uint8_t acc_x_low = imu_lsm6ds_read_byte(OUTX_L_XL);
	uint8_t acc_x_high = imu_lsm6ds_read_byte(OUTX_H_XL);

	uint8_t acc_y_low = imu_lsm6ds_read_byte(OUTY_L_XL);
	uint8_t acc_y_high = imu_lsm6ds_read_byte(OUTY_H_XL);

	uint8_t acc_z_low = imu_lsm6ds_read_byte(OUTZ_L_XL);
	uint8_t acc_z_high = imu_lsm6ds_read_byte(OUTZ_H_XL);

	int16_t acc_x = ((uint16_t)acc_x_high << 8) | acc_x_low;
	int16_t acc_y = ((uint16_t)acc_y_high << 8) | acc_y_low;
	int16_t acc_z = ((uint16_t)acc_z_high << 8) | acc_z_low;


	averages = filter_task(acc_x, acc_y, acc_z);


	steps = detect_peak(averages.avg_x, averages.avg_y, averages.avg_z);



	accel = acceleration_magnitude(averages.avg_x, averages.avg_y, averages.avg_z);

	snprintf(buffer_x, sizeof(buffer_x), "x: %d | y: %d | z: %d | steps: %d | accel: %ld\r\n", averages.avg_x, averages.avg_y, averages.avg_z, steps, accel);

	//snprintf(buffer_x, sizeof(buffer_x), "x: %d\r\n", averages.avg_x);
//	snprintf(buffer_y, sizeof(buffer_y), "y: %d\r\n", averages.avg_y);
//	snprintf(buffer_z, sizeof(buffer_z), "z: %d\r\n\n", averages.avg_z);
//	HAL_UART_Transmit(&huart2, (int16_t*) buffer_x, sizeof(buffer_x), BUFFER_SIZE);
//	HAL_UART_Transmit(&huart2, (int16_t*) buffer_y, sizeof(buffer_y), BUFFER_SIZE);
//	HAL_UART_Transmit(&huart2, (int16_t*) buffer_z, sizeof(buffer_z), BUFFER_SIZE);

	HAL_UART_Transmit(&huart2, (uint16_t*) buffer_x, sizeof(buffer_x), BUFFER_SIZE);

}

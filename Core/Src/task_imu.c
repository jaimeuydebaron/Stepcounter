/*
 * task_imu.c
 *
 *  Created on: May 8, 2025
 *      Author: juy13
 */

// System includes
#include "stdio.h"

// HAL Layer Includes
#include "usart.h"
#include "imu_lsm6ds.h"

// Private includes
#include "task_imu.h"
#include "lp_filter.h"
#include "peak_detection.h"
#include "app.h"

// Buffer size
#define BUFFER_SIZE 100

/* Program */

// Required variables for the average
static avg_t averages;
static int steps;
static int32_t acceleration;
//static char buffer[BUFFER_SIZE];

// Enable accelerometer with high performance
void imu_init(void) {

	imu_lsm6ds_write_byte(CTRL1_XL, CTRL1_XL_HIGH_PERFORMANCE);
}

// Reads the IMU and counts steps using peak_detection
void imu_task_execute(void)
{
	system_info_t system_info = get_system_info();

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

	if (system_info.current_state == STATE_NORMAL_OPERATION && system_info.goal_state == GOAL_NORMAL && detect_peak(averages.avg_x, averages.avg_y, averages.avg_z)) {
		steps = system_info.steps;
		steps += 1;
		set_system_info_steps(steps);
	}

	acceleration = acceleration_magnitude(averages.avg_x, averages.avg_y, averages.avg_z);


	//snprintf(buffer, sizeof(buffer), "x: %d | y: %d | z: %d \r\n", acc_x, acc_y, acc_z);
    //snprintf(buffer, sizeof(buffer), "x: %d | y: %d | z: %d | steps: %d | accel: %ld\r\n", averages.avg_x, averages.avg_y, averages.avg_z, steps, acceleration);
 	//HAL_UART_Transmit(&huart2, (uint16_t*) buffer, sizeof(buffer), BUFFER_SIZE);

}

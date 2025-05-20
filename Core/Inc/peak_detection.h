/*
 * peak_detection.h
 *
 *  Created on: May 12, 2025
 *      Author: juy13
 */

#ifndef INC_PEAK_DETECTION_H_
#define INC_PEAK_DETECTION_H_

#include "stdbool.h"
#include "stdint.h"
#include "stdio.h"

uint32_t acceleration_magnitude(int16_t x, int16_t y, int16_t z);
bool detect_peak(int16_t x, int16_t y, int16_t z);

#endif /* INC_PEAK_DETECTION_H_ */

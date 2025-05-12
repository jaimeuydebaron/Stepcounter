/*
 * peak_detection.h
 *
 *  Created on: May 12, 2025
 *      Author: juy13
 */

#ifndef INC_PEAK_DETECTION_H_
#define INC_PEAK_DETECTION_H_

#include <stdint.h>

int32_t acceleration_magnitude(int16_t x, int16_t y, int16_t z);
int8_t detect_peak(int16_t x, int16_t y, int16_t z);

#endif /* INC_PEAK_DETECTION_H_ */

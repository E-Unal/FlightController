/*
 * mpu6050.h
 *
 *  Created on: 16 Ara 2026
 *      Author: erhnu
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct{
	// Hangi I2C hattını kullanacağımızı seçiyoruz.
	I2C_HandleTypeDef *hi2c;

	int16_t x_acceleration;
	int16_t y_acceleration;
	int16_t z_acceleration;

	int16_t x_gyroscope;
	int16_t y_gyroscope;
	int16_t z_gyroscope;

	// Yer çekimi ivmesi (g)
	float x_acceleration_g;
	float y_acceleration_g;
	float z_acceleration_g;

	// Açısal hız (dps)
	float x_gyroscope_dps;
	float y_gyroscope_dps;
	float z_gyroscope_dps;

} mpu_t;

bool MPU_Start(mpu_t *mpu6050, I2C_HandleTypeDef *hi2c);
bool MPU_ReadData(mpu_t *mpu6050);

#endif /* INC_MPU6050_H_ */

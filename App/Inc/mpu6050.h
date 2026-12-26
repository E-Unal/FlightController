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

#define REG_SMPRT_DIV (0x19)
#define REG_CONFIG (0x1A)
#define REG_GYRO_CONFIG (0x1B)
#define REG_ACCEL_CONFIG (0x1C)
#define REG_ACCEL_CONFIG2 (0x1D)

#define MPU6050_ADDR (0x68 << 1)
#define REG_WHO_AM_I (0x75)
#define REG_PWR_MGMT_1 (0x6B)
#define REG_START_DATA (0x3B)

#define ACCEL_SCALE_8G (0.00024414f)
#define GYRO_SCALE_1000DPS (0.0305f)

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

	float x_gyro_offset;
	float y_gyro_offset;
	float z_gyro_offset;

} mpu_t;

bool MPU_Start(mpu_t *mpu6050, I2C_HandleTypeDef *hi2c);
bool MPU_ReadData(mpu_t *mpu6050);
bool MPU_Calibrate_Gyro(mpu_t *mpu6050);

#endif /* INC_MPU6050_H_ */

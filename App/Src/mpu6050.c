/*
 * mpu6050.c
 *
 *  Created on: 18 Ara 2026
 *      Author: erhnu
 */
#define MPU6050_ADDR (0x68 << 1)
#define REG_WHO_AM_I (0x75)
#define REG_PWR_MGMT_1 (0x6B)
#define REG_START_DATA (0x3B)

#include "mpu6050.h"

// Bağlantının kurulduğu ve kontrol edildiği yer.
bool MPU_Start(mpu_t *mpu6050, I2C_HandleTypeDef *hi2c){
	mpu6050->hi2c = hi2c;

	uint8_t check = 0;
	HAL_StatusTypeDef status_read = HAL_I2C_Mem_Read(mpu6050->hi2c, MPU6050_ADDR, REG_WHO_AM_I, I2C_MEMADD_SIZE_8BIT, &check, 1, 100);

	if (status_read != HAL_OK || check == 0x00 || check == 0xFF){
		return false;
	}

	uint8_t data = 0x00;
	HAL_StatusTypeDef status_write = HAL_I2C_Mem_Write(mpu6050->hi2c, MPU6050_ADDR, REG_PWR_MGMT_1, I2C_MEMADD_SIZE_8BIT, &data, 1, 100);

	if (status_write != HAL_OK){
		return false;
	}
	return true;
}

bool MPU_ReadData(mpu_t *mpu6050){
	// Verilerin tutulacağı liste.
	uint8_t raw_data[14];

	HAL_StatusTypeDef status_data = HAL_I2C_Mem_Read(mpu6050->hi2c, MPU6050_ADDR, REG_START_DATA, I2C_MEMADD_SIZE_8BIT, raw_data, 14, 100);

	if (status_data != HAL_OK){
		return false;
	}

	mpu6050->x_acceleration = (int16_t)((raw_data[0] << 8) | raw_data[1]);
	mpu6050->y_acceleration = (int16_t)((raw_data[2] << 8) | raw_data[3]);
	mpu6050->z_acceleration = (int16_t)((raw_data[4] << 8) | raw_data[5]);

	mpu6050->x_gyroscope = (int16_t)((raw_data[8] << 8) | raw_data[9]);
	mpu6050->y_gyroscope = (int16_t)((raw_data[10] << 8) | raw_data[11]);
	mpu6050->z_gyroscope = (int16_t)((raw_data[12] << 8) | raw_data[13]);

	mpu6050->x_acceleration_g = mpu6050->x_acceleration / 16384.0f;
	mpu6050->y_acceleration_g = mpu6050->y_acceleration / 16384.0f;
	mpu6050->z_acceleration_g = mpu6050->z_acceleration / 16384.0f;

	mpu6050->x_gyroscope_dps = mpu6050->x_gyroscope / 131.0f;
	mpu6050->y_gyroscope_dps = mpu6050->y_gyroscope / 131.0f;
	mpu6050->z_gyroscope_dps = mpu6050->z_gyroscope / 131.0f;

	return true;
}

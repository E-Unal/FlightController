/*
 * mpu6050.c
 *
 *  Created on: 18 Ara 2026
 *      Author: erhnu
 */
#include "mpu6050.h"

// Bağlantının kurulduğu ve kontrol edildiği yer.
bool MPU_Start(mpu_t *mpu6050, I2C_HandleTypeDef *hi2c){
	mpu6050->hi2c = hi2c;

	uint8_t check = 0;
	HAL_StatusTypeDef status_read = HAL_I2C_Mem_Read(mpu6050->hi2c, MPU6050_ADDR, REG_WHO_AM_I, I2C_MEMADD_SIZE_8BIT, &check, 1, 100);

	if (status_read != HAL_OK || (check != 0x68 && check != 0x70)){
		return false;
	}

	uint8_t data = 0x01;
	HAL_StatusTypeDef status_write = HAL_I2C_Mem_Write(mpu6050->hi2c, MPU6050_ADDR, REG_PWR_MGMT_1, I2C_MEMADD_SIZE_8BIT, &data, 1, 100);

	if (status_write != HAL_OK){
		return false;
	}

	uint8_t simple_rate = 0x00; // 1khz sample rate
	HAL_StatusTypeDef status_smprtdiv = HAL_I2C_Mem_Write(mpu6050->hi2c, MPU6050_ADDR, REG_SMPRT_DIV, I2C_MEMADD_SIZE_8BIT, &simple_rate, 1, 100);

	if (status_smprtdiv != HAL_OK){
			return false;
	}

	uint8_t config = 0x03; // 44Hz bandwitdh, delay 4.9ms
	HAL_StatusTypeDef status_config = HAL_I2C_Mem_Write(mpu6050->hi2c, MPU6050_ADDR, REG_CONFIG, I2C_MEMADD_SIZE_8BIT, &config, 1, 100);

	if (status_config != HAL_OK){
			return false;
	}

	uint8_t gyro_config = 0x02<<3; // 1000/s
	HAL_StatusTypeDef status_gyro_config = HAL_I2C_Mem_Write(mpu6050->hi2c, MPU6050_ADDR, REG_GYRO_CONFIG, I2C_MEMADD_SIZE_8BIT, &gyro_config, 1, 100);

	if (status_gyro_config != HAL_OK){
			return false;
	}

	uint8_t accel_config = 0x02<<3; // 8g
	HAL_StatusTypeDef status_accel_config = HAL_I2C_Mem_Write(mpu6050->hi2c, MPU6050_ADDR, REG_ACCEL_CONFIG, I2C_MEMADD_SIZE_8BIT, &accel_config, 1, 100);

	uint8_t accel_config2 = 0x03;
	HAL_StatusTypeDef status_accel_config2;

	if (status_accel_config != HAL_OK){
			return false;
	}

	if (check == 0x70){
		status_accel_config2 = HAL_I2C_Mem_Write(mpu6050->hi2c, MPU6050_ADDR, REG_ACCEL_CONFIG2, I2C_MEMADD_SIZE_8BIT, &accel_config2, 1, 100);

		if (status_accel_config2 != HAL_OK){
				return false;
		}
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

	mpu6050->x_acceleration_g = mpu6050->x_acceleration * ACCEL_SCALE_8G;
	mpu6050->y_acceleration_g = mpu6050->y_acceleration * ACCEL_SCALE_8G;
	mpu6050->z_acceleration_g = mpu6050->z_acceleration * ACCEL_SCALE_8G;

	mpu6050->x_gyroscope_dps = mpu6050->x_gyroscope * GYRO_SCALE_1000DPS;
	mpu6050->y_gyroscope_dps = mpu6050->y_gyroscope * GYRO_SCALE_1000DPS;
	mpu6050->z_gyroscope_dps = mpu6050->z_gyroscope * GYRO_SCALE_1000DPS;

	return true;
}

bool MPU_Calibrate_Gyro(mpu_t *mpu6050){
	HAL_Delay(50);

	uint16_t N = 500.0f;

	float x_gyro_datas = 0.0f;
	float x_gyro_average_data;

	float y_gyro_datas = 0.0f;
	float y_gyro_average_data;

	float z_gyro_datas = 0.0f;
	float z_gyro_average_data;

	for(uint16_t i = 0; i < N; i++){
		if(!MPU_ReadData(mpu6050)){
			return false;
		}

		x_gyro_datas += mpu6050->x_gyroscope_dps;
		y_gyro_datas += mpu6050->y_gyroscope_dps;
		z_gyro_datas += mpu6050->z_gyroscope_dps;

		HAL_Delay(2);
	}

	x_gyro_average_data = x_gyro_datas / N;
	y_gyro_average_data = y_gyro_datas / N;
	z_gyro_average_data = z_gyro_datas / N;

	mpu6050->x_gyro_offset = x_gyro_average_data;
	mpu6050->y_gyro_offset = y_gyro_average_data;
	mpu6050->z_gyro_offset = z_gyro_average_data;

	return true;
}

/* Includes */
#include "ism330dhcx.h"

/* Private Variables */
Struct_ISM330_t imu = {
		.gyro_bias = {0, 0, 0},
		.accel_bias = {0, 0, 0}
};
float gyro_sens;
float accel_sens;

/* Private Function Prototypes */
static HAL_StatusTypeDef IMU_Write(uint8_t reg, uint8_t data);
static HAL_StatusTypeDef IMU_Read( uint8_t reg, uint8_t*data, uint16_t len);
static void IMU_SetGyroConfig (imu_odr_t odr, imu_range_gyro_t  range);
static void IMU_SetAccelConfig(imu_odr_t odr, imu_range_accel_t range);
static float Get_Gyro_Sensitivity(imu_range_gyro_t range);
static float Get_Accel_Sensitivity(imu_range_accel_t range);

/* Public Function Definitions */
HAL_StatusTypeDef IMU_Init(imu_odr_t gyro_odr, imu_range_gyro_t gyro_range,imu_odr_t accel_odr, imu_range_accel_t accel_range)
{
	IMU_Write(ISM_CTRL3_C, 0x01); // SW reset
	HAL_Delay(10);

	uint8_t whoami;
	if (IMU_Read(ISM_WHO_AM_I, &whoami, 1) != HAL_OK) return HAL_ERROR;
	if (whoami != ISM_WHO_AM_I_VAL) return HAL_ERROR;
	printf("ISM330DH Imu detected,  whoami is 0x%02X.\n",whoami);

	IMU_SetGyroConfig(gyro_odr, gyro_range);
	HAL_Delay(10);
	IMU_SetAccelConfig(accel_odr, accel_range);
	HAL_Delay(10);
	//	IMU_Write(ISM_CTRL4_C, (0x01<<1)); //Enables gyroscope digital LPF1;
	//	HAL_Delay(10);
	//	IMU_Write(ISM_CTRL6_C, (0x03)); //Gyroscope low-pass filter (LPF1) bandwidth selection.
	//	HAL_Delay(10);
	IMU_Write(ISM_CTRL7_G, (0x01<<6));//Gyroscope digital HP filter cutoff selection
	HAL_Delay(10);

	gyro_sens  = Get_Gyro_Sensitivity(gyro_range);
	accel_sens = Get_Accel_Sensitivity(accel_range);

	return HAL_OK;
}

HAL_StatusTypeDef IMU_GetData(void)
{
	uint8_t buf[14]={0};

	// temp (2 bytes)
	if (IMU_Read(ISM_OUT_TEMP_L,buf, 14) != HAL_OK) return HAL_ERROR;
	imu.temp_raw   = (int16_t)((uint16_t)buf[1] << 8 | buf[0]);

	// gyro (6 bytes)
	imu.gyro_raw.x = (int16_t)((uint16_t)buf[3] << 8 | buf[2]);
	imu.gyro_raw.y = (int16_t)((uint16_t)buf[5] << 8 | buf[4]);
	imu.gyro_raw.z = (int16_t)((uint16_t)buf[7] << 8 | buf[6]);

	// accel (6 bytes)
	imu.accel_raw.x  = (int16_t)((uint16_t)buf[9]  << 8 | buf[8]);
	imu.accel_raw.y  = (int16_t)((uint16_t)buf[11] << 8 | buf[10]);
	imu.accel_raw.z  = (int16_t)((uint16_t)buf[13] << 8 | buf[12]);

	return HAL_OK;
}
HAL_StatusTypeDef IMU_ConvertData(void)
{
	// Convert to physical units
	imu.gyro.x = (float)(imu.gyro_raw.x - imu.gyro_bias.x) * gyro_sens; // dps
	imu.gyro.y = (float)(imu.gyro_raw.y - imu.gyro_bias.y) * gyro_sens;
	imu.gyro.z = (float)(imu.gyro_raw.z - imu.gyro_bias.z) * gyro_sens;
//	imu.gyro.x = (float)(imu.gyro_raw.x - imu.gyro_bias.x) * gyro_sens * (M_PI / 180.0f); // rad/s
//	imu.gyro.y = (float)(imu.gyro_raw.y - imu.gyro_bias.y) * gyro_sens * (M_PI / 180.0f);
//	imu.gyro.z = (float)(imu.gyro_raw.z - imu.gyro_bias.z) * gyro_sens * (M_PI / 180.0f);

	imu.accel.x = (float)(imu.accel_raw.x - imu.accel_bias.x) * accel_sens; // g
	imu.accel.y = (float)(imu.accel_raw.y - imu.accel_bias.y) * accel_sens;
	imu.accel.z = (float)(imu.accel_raw.z - imu.accel_bias.z) * accel_sens;
	imu.accel.z -= 1;
	imu.temp = 25.0f + (float)(imu.temp_raw / 256.0f); // per datasheet
	return HAL_OK;
}

HAL_StatusTypeDef IMU_Calibrate(uint16_t samples, uint16_t delay_ms)
{
	if (samples == 0) return HAL_ERROR;

	float gyro_sum[3]  = {0.0f, 0.0f, 0.0f};
	float accel_sum[3] = {0.0f, 0.0f, 0.0f};

	// Collect samples
	for (uint16_t i = 0; i < samples; i++) {
		if (IMU_GetData() != HAL_OK) return HAL_ERROR;

		gyro_sum[0]  += imu.gyro_raw.x;
		gyro_sum[1]  += imu.gyro_raw.y;
		gyro_sum[2]  += imu.gyro_raw.z;

		accel_sum[0] += imu.accel_raw.x;
		accel_sum[1] += imu.accel_raw.y;
		accel_sum[2] += imu.accel_raw.z;

		HAL_Delay(delay_ms); // allow sensor to update between samples
	}

	// Compute average biases (raw units)
	imu.gyro_bias.x  = (int16_t)(gyro_sum[0]  / samples);
	imu.gyro_bias.y  = (int16_t)(gyro_sum[1]  / samples);
	imu.gyro_bias.z  = (int16_t)(gyro_sum[2]  / samples);

	imu.accel_bias.x = (int16_t)(accel_sum[0] / samples);
	imu.accel_bias.y = (int16_t)(accel_sum[1] / samples);
	imu.accel_bias.z = (int16_t)(accel_sum[2] / samples);

	// Adjust Z accel bias to account for gravity (assuming flat placement, Z up)
	imu.accel_bias.z -= (int16_t)(1.0f / accel_sens);

	return HAL_OK;
}

/* Private Function Definitions */
static HAL_StatusTypeDef IMU_Write(uint8_t reg, uint8_t data)
{
	return HAL_I2C_Mem_Write(&hi2c2, ISM_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, ISM_I2C_TIMEOUT_MS);
}

static HAL_StatusTypeDef IMU_Read(uint8_t reg, uint8_t *data, uint16_t len)
{
	return HAL_I2C_Mem_Read(&hi2c2, ISM_ADDR, reg, I2C_MEMADD_SIZE_8BIT, data, len, ISM_I2C_TIMEOUT_MS);
}

static void IMU_SetGyroConfig(imu_odr_t odr, imu_range_gyro_t range)
{
	uint8_t regVal = (odr << 4) | range;
	IMU_Write(ISM_CTRL2_G, regVal);
	uint8_t buf=0;
	IMU_Read(ISM_CTRL2_G, &buf, 1);
	//	printf("Gyro Config CTRL2_G Reg data is 0x%02X and written val is 0x%02X, Gyro Odr ans Range is set.\n",buf,regVal);
}

static void IMU_SetAccelConfig(imu_odr_t odr, imu_range_accel_t range)
{
	uint8_t regVal = (odr << 4) | (range << 2); // |0x02
	IMU_Write(ISM_CTRL1_XL, regVal);
	uint8_t buf=0;
	IMU_Read(ISM_CTRL1_XL, &buf, 1);
	//	printf("AccelConfig CTRL1_XL Reg data is 0x%02X and written val is 0x%02X, Accel Odr ans Range is set.\n",buf,regVal);
}

static float Get_Accel_Sensitivity(imu_range_accel_t range)
{
	switch(range) {
	case imu_range_XL_2G:  return (2.0f  / 32768.0f);
	case imu_range_XL_4G:  return (4.0f  / 32768.0f);
	case imu_range_XL_8G:  return (8.0f  / 32768.0f);
	case imu_range_XL_16G: return (16.0f / 32768.0f);
	}
	return (2.0f / 32768.0f);
}

static float Get_Gyro_Sensitivity(imu_range_gyro_t range)
{
	switch(range) {
	case imu_range_G_125DPS:  return (125.0f  / 32768.0f);
	case imu_range_G_250DPS:  return (250.0f  / 32768.0f);
	case imu_range_G_500DPS:  return (500.0f  / 32768.0f);
	case imu_range_G_1000DPS: return (1000.0f / 32768.0f);
	case imu_range_G_2000DPS: return (2000.0f / 32768.0f);
	case imu_range_G_4000DPS: return (4000.0f / 32768.0f);
	}
	return (250.0f / 32768.0f);
}

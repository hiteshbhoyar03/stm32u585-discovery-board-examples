#include "iis2mdc.h"

/* Variables */
Struct_IIS2MDC_t mag;
//float mag_sensitivity;
#define mag_uT 0.15f   // microtesla (µT)
#define mag_mG 1.5f    // milligauss (mG)

/* Private functions */
static HAL_StatusTypeDef IIS2MDC_Write(uint8_t reg, uint8_t data);
static HAL_StatusTypeDef IIS2MDC_Read(uint8_t reg, uint8_t *data, uint16_t len);

/* Initialization */
HAL_StatusTypeDef Mag_Init(void) {
	IIS2MDC_Write(IIS2MDC_CFG_REG_A, 0x20); // SOFT_RST
	HAL_Delay(20);

	uint8_t whoami;
	if (IIS2MDC_Read(IIS2MDC_WHO_AM_I, &whoami, 1) != HAL_OK) return HAL_ERROR;
	if (whoami != IIS2MDC_WHO_AM_I_VAL) return HAL_ERROR;
	printf("IIS2MDC  Mag detected, whoami is 0x%02X.\n",whoami);

	IIS2MDC_Write(IIS2MDC_CFG_REG_A, 0x0C);//Output data rate configuration
	HAL_Delay(10);
	IIS2MDC_Write(IIS2MDC_CFG_REG_B, 0x01);//Enables low-pass filter
	HAL_Delay(10);
	return HAL_OK;
}

/* Get raw + converted magnetometer data */
HAL_StatusTypeDef Mag_GetData(void) {
	uint8_t buf[8];
	if (IIS2MDC_Read(IIS2MDC_OUTX_L, buf, 8) != HAL_OK) return HAL_ERROR;

	mag.raw.x = (int16_t)((uint16_t)buf[1]  << 8 | buf[0]);
	mag.raw.y = (int16_t)((uint16_t)buf[3]  << 8 | buf[2]);
	mag.raw.z = (int16_t)((uint16_t)buf[5]  << 8 | buf[4]);
	mag.temp_raw  = (int16_t)((uint16_t)buf[7]  << 8 | buf[6]);

	return HAL_OK;
}
HAL_StatusTypeDef MAG_ConvertData(void)
{
	// Convert to physical units
	mag.value.x = ((float)mag.raw.x) * mag_uT;
	mag.value.y = ((float)mag.raw.y) * mag_uT;
	mag.value.z = ((float)mag.raw.z) * mag_uT;

	return HAL_OK;
}

/* I²C Write */
static HAL_StatusTypeDef IIS2MDC_Write(uint8_t reg, uint8_t data) {
	return HAL_I2C_Mem_Write(&hi2c2, IIS2MDC_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, IIS2MDC_I2C_TIMEOUT_MS);
}

/* I²C Read */
static HAL_StatusTypeDef IIS2MDC_Read(uint8_t reg, uint8_t *data, uint16_t len) {
	return HAL_I2C_Mem_Read(&hi2c2, IIS2MDC_ADDR, reg, I2C_MEMADD_SIZE_8BIT, data, len, IIS2MDC_I2C_TIMEOUT_MS);
}

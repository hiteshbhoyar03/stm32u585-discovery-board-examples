#include "lps22hh.h"
#include <math.h>

/* Data */
LPS22HH_Data_t baro;

/* Constants */
#define PRESSURE_SENSITIVITY (1.0f / 4096.0f)  // hPa per LSB
#define TEMP_SENSITIVITY     0.01f            // °C per LSB
#define X 0.90f

/* Private prototypes */
static HAL_StatusTypeDef LPS22HH_Write(uint8_t reg, uint8_t data);
static HAL_StatusTypeDef LPS22HH_Read(uint8_t reg, uint8_t *data, uint16_t len);

HAL_StatusTypeDef Baro_Init(void) {

	LPS22HH_Write(LPS22HH_CTRL_REG2, 0x04); // SW reset
	HAL_Delay(10);

	uint8_t whoami;
	if (LPS22HH_Read(LPS22HH_WHO_AM_I, &whoami, 1) != HAL_OK) 	return HAL_ERROR;
	if (whoami != LPS22HH_WHO_AM_I_VAL) return HAL_ERROR;
	printf("LPS22HH  Baro detected, whoami is 0x%02X.\n",whoami);

	//	uint8_t temp_reg;
	//	LPS22HH_Read(LPS22HH_CTRL_REG1, &temp_reg, 1);
	//	temp_reg = temp_reg | 0x40;
	//	LPS22HH_Write(LPS22HH_CTRL_REG1, temp_reg);
	//	temp_reg = 0;
	//	LPS22HH_Read(LPS22HH_CTRL_REG1, &temp_reg, 1);
	//	temp_reg = temp_reg | 0x0c;

	LPS22HH_Write(LPS22HH_CTRL_REG1, 0x4c);

	// Enable Low Noise Mode (ODR should be lower than 100Hz. This is igonored when ODR = 100Hz or 200Hz)
	//	LPS22HH_Read(LPS22HH_CTRL_REG2, &temp_reg, 1);
	//	temp_reg = temp_reg | 0x02;
	LPS22HH_Write(LPS22HH_CTRL_REG2, 0x12);

	return HAL_OK;

}

HAL_StatusTypeDef Baro_GetData(LPS22HH_Data_t *data) {
	uint8_t buf[5];
	if (LPS22HH_Read(LPS22HH_PRESS_OUT_XL, buf, 5) != HAL_OK) return HAL_ERROR;

	int32_t raw_press = (int32_t)( (buf[2] << 16 | (buf[1] << 8) | buf[0]));
	if (raw_press & 0x00800000) raw_press |= 0xFF000000;  // sign extend

	int16_t raw_temp = (int16_t)( (buf[4] << 8 | buf[3]));

	data->pressure_raw   = raw_press;
	data->temp_raw       = raw_temp;

	data->baroAlt        = getAltitude2(data->pressure_raw/4096.f, data->temp_raw/100.f);

	data->baroAltFilt = data->baroAltFilt * X + data->baroAlt * (1.0f - X);

	return HAL_OK;
}

/* Low-level I2C */
static HAL_StatusTypeDef LPS22HH_Write(uint8_t reg, uint8_t data) {
	return HAL_I2C_Mem_Write(&hi2c2, LPS22HH_ADDR, reg, I2C_MEMADD_SIZE_8BIT,
			&data, 1, LPS22HH_I2C_TIMEOUT_MS);
}
static HAL_StatusTypeDef LPS22HH_Read(uint8_t reg, uint8_t *data, uint16_t len) {
	return HAL_I2C_Mem_Read(&hi2c2, LPS22HH_ADDR, reg, I2C_MEMADD_SIZE_8BIT,
			data, len, LPS22HH_I2C_TIMEOUT_MS);
}

#define SEA_PRESSURE 1013.25f

float getAltitude1(float pressure) //No temperature correction.
{
	return (powf((SEA_PRESSURE / pressure), 0.1902226f) - 1.0) * 44307.69396f; //145366.45f * 0.3048f = 44307.69396f;
}

float getAltitude2(float pressure, float temperature) //Get Altitude with temperature correction.
{
	return ((powf((SEA_PRESSURE / pressure), 0.1902226f) - 1.0f) * (temperature + 273.15f)) / 0.0065f;
}

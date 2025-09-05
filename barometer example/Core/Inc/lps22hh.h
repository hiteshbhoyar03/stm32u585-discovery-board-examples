#ifndef LPS22HH_H
#define LPS22HH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>

/* I2C instance */
extern I2C_HandleTypeDef hi2c2;

/* Time-out */
#define LPS22HH_I2C_TIMEOUT_MS 1

/* I2C address ( SA0 pin) */
#define LPS22HH_7BIT_ADDR     0x5D
#define LPS22HH_ADDR          (LPS22HH_7BIT_ADDR << 1)

/* WHO_AM_I */
#define LPS22HH_WHO_AM_I      0x0F
#define LPS22HH_WHO_AM_I_VAL  0xB3

/* Control registers */
#define LPS22HH_CTRL_REG1     0x10
#define LPS22HH_CTRL_REG2     0x11
#define LPS22HH_CTRL_REG3     0x12

/* Data registers */
#define LPS22HH_PRESS_OUT_XL  0x28
#define LPS22HH_TEMP_OUT_L    0x2B

/* Status register */
#define LPS22HH_STATUS        0x27

/* Data-ready masks */
#define LPS22HH_STATUS_P_DA_MASK 0x01
#define LPS22HH_STATUS_T_DA_MASK 0x02

/* Data structure */
typedef struct {
	int32_t pressure_raw;  // 24-bit signed
	int16_t temp_raw;      // 16-bit signed
	float baroAlt;
	float baroAltFilt;
} LPS22HH_Data_t;
extern LPS22HH_Data_t baro;

/* Functions */
HAL_StatusTypeDef Baro_Init(void);
HAL_StatusTypeDef Baro_GetData(LPS22HH_Data_t *data);
float getAltitude1(float pressure); //No temperature correction.
float getAltitude2(float pressure, float temperature); //Get Altitude with temperature correction.

#ifdef __cplusplus
}
#endif

#endif // LPS22HH_H


#ifndef ISM330DHCX_H      // Include guard start
#define ISM330DHCX_H

#ifdef __cplusplus       // Allow C++ compatibility if needed
extern "C" {
#endif

/* Includes */
// #pragma once
#include "main.h"
#include <stdint.h>

/* I2C Instance */
extern I2C_HandleTypeDef hi2c2;
extern float gyro_sens;
extern float accel_sens;

/* Macros & Constants */
#define ISM_I2C_TIMEOUT_MS  2

// Address config
#define ISM_7BIT_ADDR       0x6B    // SA0=HIGH on your board
#define ISM_ADDR        	(ISM_7BIT_ADDR << 1)
// Identification
#define ISM_WHO_AM_I        0x0F    // Expected value: 0x6B

// Control registers
#define ISM_CTRL1_XL        0x10    // Accelerometer control
#define ISM_CTRL2_G         0x11    // Gyroscope control
#define ISM_CTRL3_C         0x12    // Common control (SW reset, IF config)
#define ISM_CTRL4_C         0x13
#define ISM_CTRL5_C         0x14
#define ISM_CTRL6_C         0x15
#define ISM_CTRL7_G         0x16
#define ISM_CTRL8_XL        0x17
#define ISM_CTRL9_XL        0x18
#define ISM_CTRL10_C        0x19

// Status & data registers
#define ISM_STATUS_REG      0x1E
#define ISM_OUT_TEMP_L      0x20
#define ISM_OUT_TEMP_H      0x21
#define ISM_OUTX_L_G        0x22
#define ISM_OUTX_H_G        0x23
#define ISM_OUTY_L_G        0x24
#define ISM_OUTY_H_G        0x25
#define ISM_OUTZ_L_G        0x26
#define ISM_OUTZ_H_G        0x27
#define ISM_OUTX_L_A        0x28
#define ISM_OUTX_H_A        0x29
#define ISM_OUTY_L_A        0x2A
#define ISM_OUTY_H_A        0x2B
#define ISM_OUTZ_L_A        0x2C
#define ISM_OUTZ_H_A        0x2D

// FIFO registers
#define ISM_FIFO_CTRL1      0x07
#define ISM_FIFO_CTRL2      0x08
#define ISM_FIFO_CTRL3      0x09
#define ISM_FIFO_CTRL4      0x0A
#define ISM_FIFO_CTRL5      0x0B
#define ISM_FIFO_STATUS1    0x3A
#define ISM_FIFO_STATUS2    0x3B

// Embedded function registers (examples)
#define ISM_FUNC_CFG_ACCESS 0x01
#define ISM_TAP_CFG0        0x56
#define ISM_TAP_CFG1        0x57
#define ISM_TAP_CFG2        0x58

// WHO_AM_I expected value
#define ISM_WHO_AM_I_VAL   0x6B

/* Typedefs, Enums, Structs */
// ===== Struct for configuration =====
typedef struct _imu_i{
	int16_t x;
	int16_t y;
	int16_t z;
} Struct_imu_int16_t;

typedef struct _imu_f{
	float x;
	float y;
	float z;
} Struct_imu_float_t;

typedef struct _ISM330{
	int16_t temp_raw;
	Struct_imu_int16_t gyro_raw;
	Struct_imu_int16_t accel_raw;

	Struct_imu_int16_t gyro_bias;
	Struct_imu_int16_t accel_bias;

	float temp;
	Struct_imu_float_t gyro;
	Struct_imu_float_t accel;

} Struct_ISM330_t;
extern Struct_ISM330_t imu;

// ===== Enumerations for configuration =====
typedef enum {
	ism_odr_off      = 0x00,  // Power-down
	ism_odr_12Hz5    = 0x01,
	ism_odr_26Hz     = 0x02,
	ism_odr_52Hz     = 0x03,
	ism_odr_104Hz    = 0x04,
	ism_odr_208Hz    = 0x05,
	ism_odr_416Hz    = 0x06,
	ism_odr_833Hz    = 0x07,
	ism_odr_1666Hz   = 0x08,
	ism_odr_3332Hz   = 0x09,
	ism_odr_6664Hz   = 0x0A
} imu_odr_t;

typedef enum {
	imu_range_G_125DPS   = 0x02, // ±125 dps
	imu_range_G_250DPS   = 0x00, // ±250 dps
	imu_range_G_500DPS   = 0x04, // ±500 dps
	imu_range_G_1000DPS  = 0x08, // ±1000 dps
	imu_range_G_2000DPS  = 0x0C, // ±2000 dps
	imu_range_G_4000DPS  = 0x01  // ±4000 dps
} imu_range_gyro_t;

typedef enum {
	imu_range_XL_2G   = 0x00, // ±2g
	imu_range_XL_4G   = 0x02, // ±4g
	imu_range_XL_8G   = 0x03, // ±8g
	imu_range_XL_16G  = 0x01  // ±16g
} imu_range_accel_t;

/* Function Prototypes */
HAL_StatusTypeDef IMU_Init(imu_odr_t gyro_odr, imu_range_gyro_t gyro_range,imu_odr_t accel_odr, imu_range_accel_t accel_range);
HAL_StatusTypeDef IMU_GetData(void);
HAL_StatusTypeDef IMU_ConvertData(void);
HAL_StatusTypeDef IMU_Calibrate(uint16_t samples, uint16_t delay_ms);
#ifdef __cplusplus
}
#endif

#endif // ISM330DHCX_H

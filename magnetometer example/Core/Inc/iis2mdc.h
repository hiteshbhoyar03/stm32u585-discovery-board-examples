#ifndef IIS2MDC_H
#define IIS2MDC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>

/* I2C instance (extern) */
extern I2C_HandleTypeDef hi2c2;
extern float mag_sensitivity;  // scale in gauss per LSB

/* Time-out for I2C */
#define IIS2MDC_I2C_TIMEOUT_MS 2

/* I2C address (7-bit), adjust SA1 as needed */
#define IIS2MDC_7BIT_ADDR        0x1E
#define IIS2MDC_ADDR             (IIS2MDC_7BIT_ADDR << 1)

/* Registers (example addresses—please verify) */
#define IIS2MDC_WHO_AM_I        0x4F
#define IIS2MDC_WHO_AM_I_VAL    0x40

#define IIS2MDC_OFFSET_X_L      0x45
#define IIS2MDC_OFFSET_X_H      0x46
#define IIS2MDC_OFFSET_Y_L      0x47
#define IIS2MDC_OFFSET_Y_H      0x48
#define IIS2MDC_OFFSET_Z_L      0x49
#define IIS2MDC_OFFSET_Z_H      0x4A

#define IIS2MDC_CFG_REG_A       0x60
#define IIS2MDC_CFG_REG_B       0x61
#define IIS2MDC_CFG_REG_C       0x62
#define IIS2MDC_INT_CTRL_REG    0x63
#define IIS2MDC_INT_SOURCE_REG  0x64
#define IIS2MDC_INT_THS_L       0x65
#define IIS2MDC_INT_THS_H       0x66

#define IIS2MDC_STATUS_REG      0x67
#define IIS2MDC_OUTX_L          0x68
#define IIS2MDC_OUTX_H          0x69
#define IIS2MDC_OUTY_L          0x6A
#define IIS2MDC_OUTY_H          0x6B
#define IIS2MDC_OUTZ_L          0x6C
#define IIS2MDC_OUTZ_H          0x6D
#define IIS2MDC_TEMP_OUT_L      0x6E
#define IIS2MDC_TEMP_OUT_H      0x6F

/* Data struct */
typedef struct _mag_i{
	int16_t x;
	int16_t y;
	int16_t z;
} Struct_mag_int16_t;

typedef struct _mag_f{
	float x;
	float y;
	float z;
} Struct_mag_float_t;

typedef struct _IIS2MDC{
	Struct_mag_int16_t raw;
    int16_t temp_raw;
    Struct_mag_float_t value;
    float temp;
} Struct_IIS2MDC_t;
extern Struct_IIS2MDC_t mag;

/* Prototypes */
HAL_StatusTypeDef Mag_Init(void);
HAL_StatusTypeDef Mag_GetData(void);
HAL_StatusTypeDef MAG_ConvertData(void);

#ifdef __cplusplus
}
#endif

#endif // IIS2MDC_H

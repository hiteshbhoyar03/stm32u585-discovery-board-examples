#include "main.h"

#define EE_7BIT_ADDR     0x56          // from datasheet (1010110b)
#define EE_DEVADDR       (EE_7BIT_ADDR << 1)  // HAL expects left-shifted
#define EE_PAGE_SIZE     (64U)
#define EE_SIZE_BYTES    (32U * 1024U)
#define EE_TIMEOUT       (100U)

HAL_StatusTypeDef EEPROM_WaitReady(uint32_t trials);
HAL_StatusTypeDef EEPROM_Write(uint16_t memAddr, const uint8_t *data, uint16_t len);
HAL_StatusTypeDef EEPROM_Read (uint16_t memAddr, uint8_t *data, uint16_t len);
HAL_StatusTypeDef EEPROM_EraseChip(uint8_t value);
HAL_StatusTypeDef EEPROM_Fill(uint16_t memAddr, uint16_t len, uint8_t value);

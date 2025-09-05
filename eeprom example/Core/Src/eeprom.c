#include "eeprom.h"
#include <string.h>
extern I2C_HandleTypeDef hi2c2;

HAL_StatusTypeDef EEPROM_WaitReady(uint32_t trials)
{
    return HAL_I2C_IsDeviceReady(&hi2c2, EE_DEVADDR, trials, EE_TIMEOUT);
}

HAL_StatusTypeDef EEPROM_Write(uint16_t memAddr, const uint8_t *data, uint16_t len)
{
    if ((memAddr + len) > EE_SIZE_BYTES) return HAL_ERROR;
    HAL_StatusTypeDef st = HAL_OK;
    uint16_t offset = 0;

    while (offset < len)
    {
        uint16_t page_off   = (memAddr + offset) % EE_PAGE_SIZE;
        uint16_t space_in_pg= EE_PAGE_SIZE - page_off;
        uint16_t chunk      = (len - offset > space_in_pg) ? space_in_pg : (len - offset);

        st = HAL_I2C_Mem_Write(&hi2c2, EE_DEVADDR,
                               memAddr + offset, I2C_MEMADD_SIZE_16BIT,
                               (uint8_t*)&data[offset], chunk, EE_TIMEOUT);
        if (st != HAL_OK) return st;

        st = EEPROM_WaitReady(50);
        if (st != HAL_OK) return st;

        offset += chunk;
    }
    return HAL_OK;
}

HAL_StatusTypeDef EEPROM_Read(uint16_t memAddr, uint8_t *data, uint16_t len)
{
    if ((memAddr + len) > EE_SIZE_BYTES) return HAL_ERROR;
    return HAL_I2C_Mem_Read(&hi2c2, EE_DEVADDR,
                            memAddr, I2C_MEMADD_SIZE_16BIT,
                            data, len, EE_TIMEOUT);
}


HAL_StatusTypeDef EEPROM_EraseChip(uint8_t value)
{
    return EEPROM_Fill(0, EE_SIZE_BYTES, value);
}

HAL_StatusTypeDef EEPROM_Fill(uint16_t memAddr, uint16_t len, uint8_t value)
{
    uint8_t buf[EE_PAGE_SIZE];
    memset(buf, value, EE_PAGE_SIZE);
    HAL_StatusTypeDef st = HAL_OK;

    while (len > 0)
    {
        uint16_t chunk = (len > EE_PAGE_SIZE) ? EE_PAGE_SIZE : len;
        st = EEPROM_Write(memAddr, buf, chunk);
        if (st != HAL_OK) return st;

        memAddr += chunk;
        len -= chunk;
    }
    return HAL_OK;
}

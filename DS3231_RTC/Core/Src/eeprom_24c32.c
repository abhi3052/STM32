#include "eeprom_24c32.h"

HAL_StatusTypeDef EEPROM_Write(I2C_HandleTypeDef *hi2c, uint16_t memAddr, uint8_t *data, uint16_t len)
{
    uint8_t buffer[34]; // 2 bytes addr + up to 32 bytes data
    if (len > 32) len = 32; // enforce page limit

    buffer[0] = (uint8_t)(memAddr >> 8); // High byte
    buffer[1] = (uint8_t)(memAddr & 0xFF); // Low byte

    for (uint16_t i = 0; i < len; i++) {
        buffer[2 + i] = data[i];
    }

    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(hi2c, EEPROM_24C32_ADDR, buffer, len + 2, HAL_MAX_DELAY);

    HAL_Delay(5); // EEPROM write cycle time (5 ms typical)

    return status;
}

HAL_StatusTypeDef EEPROM_Read(I2C_HandleTypeDef *hi2c, uint16_t memAddr, uint8_t *data, uint16_t len)
{
    uint8_t addr[2];
    addr[0] = (uint8_t)(memAddr >> 8);
    addr[1] = (uint8_t)(memAddr & 0xFF);

    HAL_StatusTypeDef status;

    status = HAL_I2C_Master_Transmit(hi2c, EEPROM_24C32_ADDR, addr, 2, HAL_MAX_DELAY);
    if (status != HAL_OK) return status;

    return HAL_I2C_Master_Receive(hi2c, EEPROM_24C32_ADDR, data, len, HAL_MAX_DELAY);
}




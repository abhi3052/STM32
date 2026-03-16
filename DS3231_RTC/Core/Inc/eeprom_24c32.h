#ifndef __EEPROM_24C32_H__
#define __EEPROM_24C32_H__

#include "stm32f4xx_hal.h"

#define EEPROM_24C32_ADDR  (0x57 << 1)  // HAL expects 8-bit address

HAL_StatusTypeDef EEPROM_Write(I2C_HandleTypeDef *hi2c, uint16_t memAddr, uint8_t *data, uint16_t len);
HAL_StatusTypeDef EEPROM_Read(I2C_HandleTypeDef *hi2c, uint16_t memAddr, uint8_t *data, uint16_t len);

#endif


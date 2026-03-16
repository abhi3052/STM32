#ifndef __RTC_DS3231_H__
#define __RTC_DS3231_H__

#include "stm32f4xx_hal.h"

// DS3231 I2C address
#define DS3231_ADDR (0x68 << 1)   // HAL expects 8-bit address

typedef struct {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;
    uint8_t date;
    uint8_t month;
    uint16_t year;
} DS3231_TimeTypeDef;

// Functions
void DS3231_Init(I2C_HandleTypeDef *hi2c);
void DS3231_SetTime(I2C_HandleTypeDef *hi2c, DS3231_TimeTypeDef *time);
void DS3231_GetTime(I2C_HandleTypeDef *hi2c, DS3231_TimeTypeDef *time);

#endif


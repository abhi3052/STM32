#include "rtc_ds3231.h"

// ===== Helper Functions =====
static uint8_t bcd2dec(uint8_t val) {
    return ((val >> 4) * 10 + (val & 0x0F));
}

static uint8_t dec2bcd(uint8_t val) {
    return ((val / 10) << 4) | (val % 10);
}

// ===== Public Functions =====
void DS3231_Init(I2C_HandleTypeDef *hi2c) {
    // Nothing special needed for init
    // But you could check if device ACKs
    //uint8_t check;
    if (HAL_I2C_IsDeviceReady(hi2c, DS3231_ADDR, 3, HAL_MAX_DELAY) != HAL_OK) {
        // Handle error if needed
    }
}

void DS3231_SetTime(I2C_HandleTypeDef *hi2c, DS3231_TimeTypeDef *time) {
    uint8_t set_data[8];
    set_data[0] = 0x00; // start register address
    set_data[1] = dec2bcd(time->seconds);
    set_data[2] = dec2bcd(time->minutes);
    set_data[3] = dec2bcd(time->hours);
    set_data[4] = dec2bcd(time->day);    // 1-7
    set_data[5] = dec2bcd(time->date);   // 1-31
    set_data[6] = dec2bcd(time->month);  // 1-12
    set_data[7] = dec2bcd(time->year % 100); // only last two digits

    HAL_I2C_Master_Transmit(hi2c, DS3231_ADDR, set_data, 8, HAL_MAX_DELAY);
}

void DS3231_GetTime(I2C_HandleTypeDef *hi2c, DS3231_TimeTypeDef *time) {
    uint8_t reg = 0x00;
    uint8_t data[7];

    HAL_I2C_Master_Transmit(hi2c, DS3231_ADDR, &reg, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(hi2c, DS3231_ADDR, data, 7, HAL_MAX_DELAY);

    time->seconds = bcd2dec(data[0] & 0x7F);
    time->minutes = bcd2dec(data[1]);
    time->hours   = bcd2dec(data[2] & 0x3F);
    time->day     = bcd2dec(data[3]);
    time->date    = bcd2dec(data[4]);
    time->month   = bcd2dec(data[5] & 0x1F);
    time->year    = 2000 + bcd2dec(data[6]); // DS3231 stores only last 2 digits
}




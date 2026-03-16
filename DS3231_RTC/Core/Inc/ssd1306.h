#ifndef __SSD1306_H__
#define __SSD1306_H__

#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

// SSD1306 default I2C address
#define SSD1306_I2C_ADDR (0x3C << 1)

// Screen resolution
#define SSD1306_WIDTH    128
#define SSD1306_HEIGHT   64

// Public functions
void SSD1306_Init(I2C_HandleTypeDef *hi2c);
void SSD1306_Clear(void);
void SSD1306_UpdateScreen(I2C_HandleTypeDef *hi2c);
void SSD1306_GotoXY(uint8_t x, uint8_t y);
void SSD1306_Puts(char* str);

#endif


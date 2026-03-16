#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

void SSD1306_Init(void);
void SSD1306_Command(uint8_t cmd);
void SSD1306_Data(uint8_t *data, uint16_t size);
void SSD1306_Clear(void);
void SSD1306_SetCursor(uint8_t page, uint8_t column);
void SSD1306_Test(void);
#define SSD1306_ADDR (0x3C << 1)

#endif


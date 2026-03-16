#ifndef I2C_H
#define I2C_H

#include "stm32f401xc.h"
#include <stdint.h>

void I2C1_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Address(uint8_t addr);
void I2C_Write(uint8_t data);

#endif

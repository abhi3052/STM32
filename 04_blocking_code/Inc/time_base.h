#ifndef __TIME_BASE__
#define __TIME_BASE__

#include <stdio.h>
#include <stdint.h>

void SysTick_Init(void);
uint32_t GetTick(void);
void Delay_ms(uint32_t delay) ;

#endif

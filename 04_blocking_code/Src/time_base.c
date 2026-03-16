#include "time_base.h"
#include "stm32f401xc.h"

volatile uint32_t g_tick = 0;
volatile uint32_t g_current_tick_p = 0;


void SysTick_Handler(void)
{
    g_tick++;   // Increment every 1ms
}

uint32_t GetTick(void)
{
    return g_tick;
}


void Delay_ms(uint32_t delay)
{
    uint32_t start = GetTick();

    while ((GetTick() - start) < delay)
    {
        // wait
    }
}

void SysTick_Init(void)
{
    SysTick->LOAD = 16000000 - 1;   // 1ms @16MHz
    SysTick->VAL  = 0;           // Clear current value

    SysTick->CTRL = 0;
    SysTick->CTRL |= (1 << 2);   // CLKSOURCE = Processor clock
    SysTick->CTRL |= (1 << 1);   // Enable interrupt
    SysTick->CTRL |= (1 << 0);   // Enable SysTick
    __enable_irq() ; //Enable Global Interrupt
}

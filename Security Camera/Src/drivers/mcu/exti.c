#include "exti.h"

volatile int motion_flag = 0;

void EXTI0_IRQHandler(void)
{
    if(EXTI->PR & (1<<0))
    {
        motion_flag = 1;

        EXTI->PR |= (1<<0);   // clear interrupt
    }
}

void exti_init(GPIO_TypeDef *port, int pin)
{
    /* enable SYSCFG clock */
    RCC->APB2ENR |= (1<<14);

    /* configure EXTI source */

    if(port == GPIOA)
        SYSCFG->EXTICR[pin/4] &= ~(0xF << ((pin%4)*4));

    else if(port == GPIOB)
        SYSCFG->EXTICR[pin/4] |=  (1 << ((pin%4)*4));

    else if(port == GPIOC)
        SYSCFG->EXTICR[pin/4] |=  (2 << ((pin%4)*4));

    /* enable interrupt mask */
    EXTI->IMR |= (1<<pin);

    /* rising edge trigger */
    EXTI->RTSR |= (1<<pin);

    /* enable NVIC interrupt */
    NVIC_EnableIRQ(EXTI0_IRQn);
}

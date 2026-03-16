#include "led.h"

void LED_Init(void)
{
    /* Enable GPIOC clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    /* Set PC13 as output */
    GPIOC->MODER &= ~(3 << (13 * 2));
    GPIOC->MODER |=  (1 << (13 * 2));

    /* Push-pull */
    GPIOC->OTYPER &= ~(1 << 13);

    /* No pull-up/down */
    GPIOC->PUPDR &= ~(3 << (13 * 2));
}

void LED_On(void)
{
    /* Active LOW LED (common on STM32 boards) */
    GPIOC->BSRR = (1 << (13 + 16));
}

void LED_Off(void)
{
    GPIOC->BSRR = (1 << 13);
}

void LED_Toggle(void)
{
    GPIOC->ODR ^= (1 << 13);
}

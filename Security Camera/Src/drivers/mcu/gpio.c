#include "gpio.h"

static void gpio_enable_clock(GPIO_TypeDef *port)
{
    if(port == GPIOA) RCC->AHB1ENR |= (1<<0);
    else if(port == GPIOB) RCC->AHB1ENR |= (1<<1);
    else if(port == GPIOC) RCC->AHB1ENR |= (1<<2);
    else if(port == GPIOH) RCC->AHB1ENR |= (1<<7);
}

void gpio_init_input(GPIO_TypeDef *port, int pin)
{
    gpio_enable_clock(port);

    port->MODER &= ~(3 << (pin * 2));   // input mode
}

void gpio_init_output(GPIO_TypeDef *port, int pin)
{
    gpio_enable_clock(port);

    port->MODER &= ~(3 << (pin * 2));
    port->MODER |=  (1 << (pin * 2));   // output mode
}

int gpio_read(GPIO_TypeDef *port, int pin)
{
    return (port->IDR & (1<<pin)) != 0;
}

void gpio_write(GPIO_TypeDef *port, int pin, int state)
{
    if(state)
        port->BSRR = (1<<pin);
    else
        port->BSRR = (1<<(pin+16));
}

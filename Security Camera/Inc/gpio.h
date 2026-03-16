#ifndef GPIO_H
#define GPIO_H

#include "stm32f401xc.h"

void gpio_init_input(GPIO_TypeDef *port, int pin);
void gpio_init_output(GPIO_TypeDef *port, int pin);

int gpio_read(GPIO_TypeDef *port, int pin);
void gpio_write(GPIO_TypeDef *port, int pin, int state);

#endif

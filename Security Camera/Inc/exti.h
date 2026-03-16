#ifndef EXTI_H
#define EXTI_H

#include "stm32f4xx.h"

void exti_init(GPIO_TypeDef *port, int pin);

#endif

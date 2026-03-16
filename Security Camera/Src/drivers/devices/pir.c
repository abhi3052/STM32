#include "pir.h"
#include "gpio.h"
#include "exti.h"

#define PIR_PORT GPIOA
#define PIR_PIN  0

void PIR_Init(void)
{
    gpio_init_input(PIR_PORT, PIR_PIN);
    exti_init(PIR_PORT,PIR_PIN);
}

uint8_t PIR_IsMotionDetected(void)
{
    return gpio_read(PIR_PORT, PIR_PIN);
}

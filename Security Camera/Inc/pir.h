#ifndef PIR_H
#define PIR_H

#include <stdint.h>
#include "stm32f401xc.h"

/* PIR sensor configuration */
#define PIR_PORT   GPIOA
#define PIR_PIN    0

/* Function prototypes */
void PIR_Init(void);
uint8_t PIR_IsMotionDetected(void);

#endif

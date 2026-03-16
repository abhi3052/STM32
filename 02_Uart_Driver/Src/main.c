#include "led.h"
#include "uart2.h"

int main(void)
{
	LED_Init();
	UART2_Init();

	while(1)
	{
		 //printf("Hello Abhishek\r\n");
		 for (volatile int i = 0; i < 500000; i++);

		//LED_On();
		//for(int i=0; i<90000;i++);
		//LED_Off();
		//for(int i=0; i<90000;i++);
	}
}

#include "led.h"
#include "uart2.h"
#include "time_base.h"

int main(void)
{
	LED_Init();
	UART2_Init();
	SysTick_Init() ;  //time Base

	while(1)
	{
		 //printf("Hello Abhishek\r\n");
		 //for (volatile int i = 0; i < 500000; i++);

		Delay_ms(1) ;
		printf("Hello Abhishek\r\n");

		//LED_On();
		//for(int i=0; i<90000;i++);
		//LED_Off();
		//for(int i=0; i<90000;i++);
	}
}

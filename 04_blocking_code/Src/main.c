#include "led.h"
#include "uart2.h"
#include "time_base.h"

void Motor_Run(void);
void Motor_Stop(void);
void Valve_Open(void);
void Valve_Close(void);


int motor_main(void)
{
  while(1)
  {
	  Motor_Run();
	  Delay_ms(1) ;
	  Motor_Stop();
	  Delay_ms(1) ;
  }
}

int valve_main(void)
{
  while(1)
  {
	  Valve_Open();
	  Delay_ms(1) ;
	  Valve_Close();
	  Delay_ms(1) ;
  }
}


int main(void)
{
	uint32_t volatile start = 0U ;

	LED_Init();
	UART2_Init();
	SysTick_Init() ;  //time Base

	if(start)
	{
		motor_main();
	}
	else
	{
		valve_main();
	}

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

void Motor_Run(void)
{
    printf("Motor Running\r\n");
}

void Motor_Stop(void)
{
    printf("Motor Stopped\r\n");
}

void Valve_Open(void)
{
    printf("Valve Opening\r\n");
}

void Valve_Close(void)
{
    printf("Valve Closing\r\n");
}



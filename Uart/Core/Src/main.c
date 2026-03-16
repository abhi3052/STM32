/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
typedef enum {
    AT_STATE_INIT = 0,
    AT_STATE_ECHO_OFF,
    AT_STATE_CHECK_SIM,
    AT_STATE_SIGNAL_QUALITY,
    AT_STATE_NETWORK_REG,
    AT_STATE_GPRS_REG,
    AT_STATE_SET_MODE,
    AT_STATE_SET_APN,
    AT_STATE_ACTIVATE_PDP,
    AT_STATE_CHECK_PDP,
    AT_STATE_OPEN_SOCKET,
    AT_STATE_SEND_DATA,
    AT_STATE_CLOSE_SOCKET,
    AT_STATE_DONE,
    AT_STATE_ERROR
} AT_State_t;


typedef struct {
    const char* command;
    const char* expected_response;
    uint32_t timeout_ms;
} AT_Command_t;


AT_State_t current_state = AT_STATE_INIT;

unsigned char  send_and_validate(const char* cmd, const char* expected, uint32_t timeout) {
    //memset(rx_buffer, 0, RX_BUFFER_SIZE);
   // HAL_UART_Transmit(&huart1, (uint8_t*)cmd, strlen(cmd), 100);
  //  HAL_UART_Receive(&huart1, rx_buffer, RX_BUFFER_SIZE, timeout);
   // return strstr((char*)rx_buffer, expected) != 0;
	return 0 ;
}


void EC200U_Task(void) {
    switch (current_state) {
        case AT_STATE_INIT:
            if (send_and_validate("AT\r\n", "OK", 1000))
                current_state = AT_STATE_ECHO_OFF;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_ECHO_OFF:
            if (send_and_validate("ATE0\r\n", "OK", 1000))
                current_state = AT_STATE_CHECK_SIM;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_CHECK_SIM:
            if (send_and_validate("AT+CPIN?\r\n", "READY", 1000))
                current_state = AT_STATE_SIGNAL_QUALITY;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_SIGNAL_QUALITY:
            if (send_and_validate("AT+CSQ\r\n", "+CSQ", 1000))
                current_state = AT_STATE_NETWORK_REG;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_NETWORK_REG:
            if (send_and_validate("AT+CREG?\r\n", "+CREG: 0,1", 1000) || send_and_validate("AT+CREG?\r\n", "+CREG: 0,5", 1000))
                current_state = AT_STATE_GPRS_REG;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_GPRS_REG:
            if (send_and_validate("AT+CGREG?\r\n", "+CGREG: 0,1", 1000) || send_and_validate("AT+CGREG?\r\n", "+CGREG: 0,5", 1000))
                current_state = AT_STATE_SET_MODE;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_SET_MODE:
            if (send_and_validate("AT+QCFG=\"iotopmode\",2\r\n", "OK", 1000))
                current_state = AT_STATE_SET_APN;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_SET_APN:
            if (send_and_validate("AT+QICSGP=1,1,\"jionet\",\"\",\"\",1\r\n", "OK", 1000)) // Change APN as needed
                current_state = AT_STATE_ACTIVATE_PDP;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_ACTIVATE_PDP:
            if (send_and_validate("AT+QIACT=1\r\n", "OK", 2000))
                current_state = AT_STATE_CHECK_PDP;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_CHECK_PDP:
            if (send_and_validate("AT+QIACT?\r\n", "+QIACT", 1000))
                current_state = AT_STATE_OPEN_SOCKET;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_OPEN_SOCKET:
            if (send_and_validate("AT+QIOPEN=1,0,\"TCP\",\"example.com\",80,0,1\r\n", "OK", 3000))
                current_state = AT_STATE_SEND_DATA;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_SEND_DATA:
            if (send_and_validate("AT+QISEND=0,13\r\n", ">", 1000)) {
                // Then send actual data
               // HAL_UART_Transmit(&huart1, (uint8_t*)"Hello World\r\n", 13, 100);
                current_state = AT_STATE_CLOSE_SOCKET;
            } else {
                current_state = AT_STATE_ERROR;
            }
            break;

        case AT_STATE_CLOSE_SOCKET:
            if (send_and_validate("AT+QICLOSE=0\r\n", "OK", 1000))
                current_state = AT_STATE_DONE;
            else
                current_state = AT_STATE_ERROR;
            break;

        case AT_STATE_DONE:
            //printf("Network connection successful!\n");
            break;

        case AT_STATE_ERROR:
            //printf("Error occurred in state %d\n", current_state);
            break;
    }
}





/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

uint8_t Buffer[247] = "WELCOME ABHISHEK \n \r" ;
uint8_t Rx_Buffer[100] ;
uint8_t Rx_Data,Rx_Buffer_Index ;
uint8_t Transfer_COmplete ;

uint8_t AT_Command[] = "AT\r\n";  // AT command to test EC200U
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM4_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim4);
  //HAL_UART_Receive_IT(&huart2,Rx_Data,1);
   HAL_UART_Receive_IT(&huart2, &Rx_Data, 1);
   HAL_Delay(50);
   // Send AT command to EC200U
   HAL_UART_Transmit(&huart2, AT_Command, sizeof(AT_Command) - 1, 100);

   // Start UART reception in interrupt mode
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 84;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 84-1;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 1000-1;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET); // Default OFF
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
unsigned short millisec;
unsigned char sec;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	millisec++;

	if(millisec>=1000)
	{
		millisec = 0;
		sec++;
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  /* Prevent unused argument(s) compilation warning */
 // UNUSED(huart);
  /* NOTE: This function should not be modified, when the callback is needed,
           the HAL_UART_RxCpltCallback could be implemented in the user file
   */
  if (huart->Instance == USART2)
      {
         /* if (Rx_Data[0] == '1')
          {
              HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); // Turn ON LED
              char msg[] = "LED ON\r\n";
              HAL_UART_Transmit(&huart2, (uint8_t*)msg, sizeof(msg) - 1, 10);
          }
          else if (Rx_Data[0] == '0')
          {
              HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET); // Turn OFF LED
              char msg[] = "LED OFF\r\n";
              HAL_UART_Transmit(&huart2, (uint8_t*)msg, sizeof(msg) - 1, 10);
          }
          HAL_UART_Receive_IT(&huart2, Rx_Data, 1); // Restart reception*/

	          // Print received response
	          //HAL_UART_Transmit(&huart2, Rx_Data, 1, 100);
	  	  	  Rx_Buffer[Rx_Buffer_Index++] = Rx_Data;

	  	  	  if(Rx_Buffer_Index >90)Rx_Buffer_Index = 0;
	          // Restart UART reception
	          HAL_UART_Receive_IT(&huart2, &Rx_Data, 1);
      }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

#include "uart2.h"
#include "stm32f401xc.h"

int __io_putchar(int ch)
{
	UART2_Write(ch);
    return ch;
}

void UART2_Init(void)
{
    /* 1. Enable Clocks */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;   // Enable GPIOA
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN; // Enable USART2

    /* 2. Configure PA2 as Alternate Function */
    GPIOA->MODER &= ~(3 << (2 * 2));
    GPIOA->MODER |=  (2 << (2 * 2));   // AF mode (10)

    /* 3. Select AF7 for USART2 */
    GPIOA->AFR[0] &= ~(0xF << (2 * 4));
    GPIOA->AFR[0] |=  (7 << (2 * 4));  // AF7

    /* 4. Set baud rate (Assuming 16 MHz clock) */
    USART2->BRR = 0x0683;  // 9600 baud @ 16MHz

    /* 5. Enable transmitter */
    USART2->CR1 |= USART_CR1_TE;

    /* 6. Enable USART */
    USART2->CR1 |= USART_CR1_UE;
}

void UART2_Write(int ch)
{
    while (!(USART2->SR & USART_SR_TXE));  // Wait until TX empty
    USART2->DR = (ch & 0xFF);
}

void UART2_WriteChar(char ch)
{
    while (!(USART2->SR & USART_SR_TXE));  // Wait until TX empty
    USART2->DR = ch;
}

void UART2_WriteString(char *str)
{
    while (*str)
    {
        UART2_WriteChar(*str++);
    }
}


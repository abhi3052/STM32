#include "uart.h"

#define UART_BUFFER_SIZE 128

static volatile char rx_buffer[UART_BUFFER_SIZE];
static volatile uint16_t rx_head = 0;
static volatile uint16_t rx_tail = 0;

/* ----------- UART2 INIT ----------- */
void uart2_init(uint32_t baudrate)
{
    /* Enable clocks */
    RCC->AHB1ENR |= (1<<0);     // GPIOA clock
    RCC->APB1ENR |= (1<<17);    // USART2 clock

    /* PA2, PA3 -> Alternate Function */
    GPIOA->MODER &= ~(3<<(2*2));
    GPIOA->MODER |=  (2<<(2*2));

    GPIOA->MODER &= ~(3<<(3*2));
    GPIOA->MODER |=  (2<<(3*2));

    /* Select AF7 (USART2) */
    GPIOA->AFR[0] &= ~(0xF<<(2*4));
    GPIOA->AFR[0] |=  (7<<(2*4));

    GPIOA->AFR[0] &= ~(0xF<<(3*4));
    GPIOA->AFR[0] |=  (7<<(3*4));

    /* Configure baud rate (assuming 16 MHz clock) */
    USART2->BRR = 16000000 / baudrate;

    /* Enable RX + TX */
    USART2->CR1 |= (1<<2);   // RE
    USART2->CR1 |= (1<<3);   // TE

    /* Enable RX interrupt */
    USART2->CR1 |= (1<<5);

    /* Enable USART */
    USART2->CR1 |= (1<<13);

    /* Enable interrupt in NVIC */
    NVIC_EnableIRQ(USART2_IRQn);
}

/* ----------- UART WRITE CHAR ----------- */
void uart2_write_char(char c)
{
    while(!(USART2->SR & (1<<7)));   // wait TXE
    USART2->DR = c;
}

/* ----------- UART WRITE STRING ----------- */
void uart2_write_string(char *str)
{
    while(*str)
    {
        uart2_write_char(*str++);
    }
}

/* ----------- UART AVAILABLE ----------- */
int uart2_available(void)
{
    return (rx_head != rx_tail);
}

/* ----------- UART READ ----------- */
char uart2_read(void)
{
    if(rx_head == rx_tail)
        return 0;

    char c = rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1) % UART_BUFFER_SIZE;

    return c;
}

/* ----------- UART INTERRUPT HANDLER ----------- */
void USART2_IRQHandler(void)
{
    if(USART2->SR & (1<<5))   // RXNE flag
    {
        char c = USART2->DR;

        uint16_t next = (rx_head + 1) % UART_BUFFER_SIZE;

        if(next != rx_tail)
        {
            rx_buffer[rx_head] = c;
            rx_head = next;
        }
    }
}

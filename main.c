
#include "stm32f4xx.h"

/* USART2 initialization */
void USART2_init(void)
{
    // Enable GPIOA and USART2 clocks
    RCC->AHB1ENR |= (1U << 0);
    RCC->APB1ENR |= (1U << 17);

    // Configure PA2 and PA3 as alternate function
    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |= ((2U << 4) | (2U << 6));

    // Select AF7 for USART2
    GPIOA->AFR[0] &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA->AFR[0] |= ((7U << 8) | (7U << 12));

    // Baud rate: 9600 bps at 16 MHz
    USART2->BRR = (104U << 4) | 3U;

    // Enable transmitter and receiver
    USART2->CR1 = (1U << 3) | (1U << 2);

    // Enable USART2
    USART2->CR1 |= (1U << 13);
}

/* Transmit one character */
void uart_write(uint8_t c)
{
    // Wait until transmit data register is empty
    while (!(USART2->SR & (1U << 7)))
    {
    }

    USART2->DR = c;
}

/* Transmit a string */
void uart_print(const char *str)
{
    while (*str)
    {
        uart_write(*str++);
    }
}

/* Main program */
int main(void)
{
    USART2_init();

    // Enable GPIOC clock
    RCC->AHB1ENR |= (1U << 2);

    // Configure PC13 as input
    GPIOC->MODER &= ~(3U << 26);

    // Enable internal pull-up resistor
    GPIOC->PUPDR &= ~(3U << 26);
    GPIOC->PUPDR |= (1U << 26);

    // Display startup message
    uart_print("\r\n[SYSTEM] Milestone 2 USART2 Telemetry Ready.\r\n");

    uint32_t prev_state = 1;

    while (1)
    {
        // Read push-button status
        uint32_t current_state =
            (GPIOC->IDR & (1U << 13)) ? 1 : 0;

        // Detect falling edge
        if (prev_state == 1 && current_state == 0)
        {
            uart_print("EVENT: Button Pressed!\r\n");

            // Simple software debounce
            for (volatile int i = 0; i < 100000; i++)
            {
            }
        }

        prev_state = current_state;
    }
}

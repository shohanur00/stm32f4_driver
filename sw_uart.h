#ifndef SW_UART_H
#define SW_UART_H

#include "stm32f4xx.h"
#include "gpio.h"
#include "delay.h"

typedef enum { SWUART_PARITY_NONE = 0, SWUART_PARITY_EVEN, SWUART_PARITY_ODD } SWUART_Parity_t;
typedef enum { SWUART_STOPBITS_1 = 1, SWUART_STOPBITS_2 = 2 } SWUART_StopBits_t;

typedef struct {
    GPIO_TypeDef *TX_Port;
    uint16_t TX_Pin;
    GPIO_TypeDef *RX_Port;
    uint16_t RX_Pin;

    uint32_t baudrate;
    uint32_t bit_time_us;

    SWUART_Parity_t parity;
    SWUART_StopBits_t stop_bits;

    uint8_t tx_buffer[64];
    uint8_t tx_head;
    uint8_t tx_tail;

    uint8_t rx_buffer[64];
    uint8_t rx_head;
    uint8_t rx_tail;

    uint8_t tx_byte;
    uint8_t tx_bit_index;

    uint8_t rx_byte;
    uint8_t rx_bit_index;
    uint8_t receiving;
} SW_UART_Handle_t;

// Initialization
void SW_UART_Init(SW_UART_Handle_t *huart,
                  GPIO_TypeDef *TX_Port, uint16_t TX_Pin,
                  GPIO_TypeDef *RX_Port, uint16_t RX_Pin,
                  uint32_t baudrate,
                  SWUART_Parity_t parity,
                  SWUART_StopBits_t stop_bits);

// Transmit functions
void SW_UART_SendByte(SW_UART_Handle_t *huart, uint8_t data);
void SW_UART_SendString(SW_UART_Handle_t *huart, char *str);

// Receive functions
uint8_t SW_UART_Available(SW_UART_Handle_t *huart);
uint8_t SW_UART_ReceiveByte(SW_UART_Handle_t *huart);
static void SWUART_Timer_Init(void);
inline void SWUART_Timer_Interrupt_Enable(void);
inline void SWUART_Timer_Interrupt_Disable(void);
void TIM2_IRQHandler(void);

#endif

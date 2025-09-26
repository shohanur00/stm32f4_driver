#include "sw_uart.h"

uint8_t bit_count = 0;
uint8_t dataByte ;

// ------------------ Parity Calculation ------------------
static uint8_t SWUART_CalcParity(uint8_t data, SWUART_Parity_t parity)
{
    if(parity == SWUART_PARITY_NONE) return 0;

    uint8_t count = 0;
    for(uint8_t i=0; i<8; i++)
        if(data & (1 << i)) count++;

    if(parity == SWUART_PARITY_EVEN) return (count % 2) ? 1 : 0;
    else return (count % 2) ? 0 : 1; // Odd parity
}

static void SWUART_Timer_Init(void){
	
		RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
		TIM2->PSC = 0;
		TIM2->ARR = 1664-1;   //for 16MHz 9600 baud rate
	
		//TIM2->DIER |= TIM_DIER_UIE;
		NVIC_EnableIRQ(TIM2_IRQn);
		//TIM2->CR1 |= TIM_CR1_CEN;
	
}


/*inline void SWUART_Timer_Interrupt_Enable(void){
	
		TIM2->DIER |= TIM_DIER_UIE;		
		TIM2->CR1 |= TIM_CR1_CEN;
	
}


inline void SWUART_Timer_Interrupt_Disable(void){
	
	TIM2->DIER &= ~TIM_DIER_UIE;
	TIM2->CR1 &= ~TIM_CR1_CEN; // Stop timer
}
*/

// ------------------ Initialization ------------------
void SW_UART_Init(SW_UART_Handle_t *huart,
                  GPIO_TypeDef *TX_Port, uint16_t TX_Pin,
                  GPIO_TypeDef *RX_Port, uint16_t RX_Pin,
                  uint32_t baudrate,
                  SWUART_Parity_t parity,
                  SWUART_StopBits_t stop_bits)
{
    huart->TX_Port = TX_Port;
    huart->TX_Pin = TX_Pin;
    huart->RX_Port = RX_Port;
    huart->RX_Pin = RX_Pin;
    huart->baudrate = baudrate;
    huart->bit_time_us = 1000000 / baudrate;
    huart->parity = parity;
    huart->stop_bits = stop_bits;

    huart->tx_head = huart->tx_tail = 0;
    huart->rx_head = huart->rx_tail = 0;
    huart->tx_bit_index = 0;
    huart->receiving = 0;

    // GPIO Init
    GPIO_Init(TX_Port, TX_Pin, GPIO_MODE_OUTPUT, GPIO_OTYPE_PP, GPIO_NOPULL, GPIO_SPEED_HIGH);
    GPIO_SetPin(TX_Port, TX_Pin); // idle HIGH

    GPIO_Init(RX_Port, RX_Pin, GPIO_MODE_INPUT, GPIO_OTYPE_PP, GPIO_NOPULL, GPIO_SPEED_HIGH);
		SWUART_Timer_Init();

    // Configure EXTI for RX pin falling edge (start bit)
    // NVIC and timer initialization should be done in main.c
}

// ------------------ Transmit ------------------
void SW_UART_SendByte(SW_UART_Handle_t *huart, uint8_t data)
{
    //uint8_t next = (huart->tx_head + 1) % sizeof(huart->tx_buffer);
    //while(next == huart->tx_tail); // wait if buffer full
    //huart->tx_buffer[huart->tx_head] = data;
    //huart->tx_head = next;
		if(bit_count == 0){
			
			dataByte = data;
			TIM2->DIER |= TIM_DIER_UIE;		
		TIM2->CR1 |= TIM_CR1_CEN;
			
		}

}

// Send string
void SW_UART_SendString(SW_UART_Handle_t *huart, char *str)
{
    while(*str) SW_UART_SendByte(huart, *str++);
}

void TIM2_IRQHandler(void)
{
    if (TIM2->SR & TIM_SR_UIF)   // Update interrupt flag
    {
        TIM2->SR &= ~TIM_SR_UIF; // Clear flag
				
				if(dataByte & (1 << bit_count)){
						GPIO_SetPin(GPIOA, 5);
				}
				else{
						GPIO_ResetPin(GPIOA,5);
				}
				bit_count++;
				
				if(bit_count >= 8){
							TIM2->DIER &= ~TIM_DIER_UIE;
							TIM2->CR1 &= ~TIM_CR1_CEN; // Stop timer
							bit_count = 0;
				}
        // ---- Your Code ----
        //GPIO_TogglePin(GPIOA, 5);  // Example: Toggle LED on PA5
				
		}
}


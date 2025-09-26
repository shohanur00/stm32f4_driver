#include "stm32f4xx.h" 
#include "gpio.h"
#include "delay.h"
#include "sw_uart.h"

SW_UART_Handle_t huart;

int main(void){
	
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	GPIO_Init(GPIOA,5,GPIO_MODE_OUTPUT,GPIO_OTYPE_PP,GPIO_NOPULL,GPIO_SPEED_LOW);
	Delay_Init();
	SW_UART_Init(&huart,GPIOA,2,GPIOA,3,9600,SWUART_PARITY_NONE,SWUART_STOPBITS_1);
	
	while(1){
		SW_UART_SendByte(&huart,'A');
		//GPIO_TogglePin(GPIOA,5);
		Delay_ms(500);	
	}
	
}
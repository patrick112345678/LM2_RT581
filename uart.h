#include "at32f4xx.h"   

#define USART_FLAG_TXE 0x40

void UartInit(USART_Type *USARTx);
void UART_GPIO_Disable(void);


#include "at32f4xx.h"              /* STM32F10x Library Definitions      */
#include <stdio.h>
#include <rt_misc.h>

void UART_RCC_Config(USART_Type *USARTx)
{
  if (USARTx == USART1)
  {
		RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_GPIOA, ENABLE);
		RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_USART1 | RCC_APB2PERIPH_AFIO, ENABLE);
  }
  else if (USARTx == USART2)
  {
		RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_GPIOA, ENABLE);
		RCC_APB1PeriphClockCmd(RCC_APB1PERIPH_USART2, ENABLE);
  }
  else if (USARTx == USART3)
  {
    RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_GPIOB, ENABLE);
		RCC_APB1PeriphClockCmd(RCC_APB1PERIPH_USART3, ENABLE);
  }
	else if (USARTx == UART7)
  {
    RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_GPIOB, ENABLE);
		RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_UART7, ENABLE);  //0306
  }
}


void UART_GPIO_Config(USART_Type *USARTx)
{
  GPIO_InitType GPIO_InitStruct;

	if (USARTx == USART1)
	{
    /* Configure USART1 Rx(PA10) & Tx(PA9) as alternate function */
	  GPIO_InitStruct.GPIO_Pins = GPIO_Pins_10;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStruct);
		
	  GPIO_InitStruct.GPIO_Pins = GPIO_Pins_9;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStruct);
  }
	else if (USARTx == USART2)
	{
    /* Configure USART2 Rx(PA3) & Tx(PA2) as alternate function */
	  GPIO_InitStruct.GPIO_Pins = GPIO_Pins_3;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStruct);
				
	  GPIO_InitStruct.GPIO_Pins = GPIO_Pins_2;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStruct);
  }
	else if (USARTx == USART3)
	{
		/* Configure USART3 Rx(PB11) & Tx(PB10) as alternate function */
		GPIO_InitStruct.GPIO_Pins = GPIO_Pins_11;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOB, &GPIO_InitStruct);
				
		GPIO_InitStruct.GPIO_Pins = GPIO_Pins_10;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOB, &GPIO_InitStruct);
  }
	else if (USARTx == UART7)
	{
		/* Configure UART7 Rx(PB3) & Tx(PB4) as alternate function */
		GPIO_InitStruct.GPIO_Pins = GPIO_Pins_3;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOB, &GPIO_InitStruct);
				
		GPIO_InitStruct.GPIO_Pins = GPIO_Pins_4;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOB, &GPIO_InitStruct);
  }
}


void UART_Set(USART_Type *USARTx)
{
  USART_InitType USART_InitStructure;
  USART_ClockInitType USART_ClockInitStructure;
  NVIC_InitType NVIC_InitStructure;
     
  /* USART1 configured as follow:
      - BaudRate = 115200 baud  
      - Word Length = 8 Bits
      - One Stop Bit
      - No parity
      - Hardware flow control disabled (RTS and CTS signals)
      - Receive and transmit enabled
      - USART Clock disabled
      - USART CPOL: Clock is active low
      - USART CPHA: Data is captured on the middle 
      - USART LastBit: The clock pulse of the last data bit is not output to 
                       the SCLK pin
  */
  USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
  USART_InitStructure.USART_StopBits            = USART_StopBits_1;
  USART_InitStructure.USART_Parity              = USART_Parity_No;
  USART_InitStructure.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;

  USART_ClockInitStructure.USART_Clock          = USART_Clock_Disable;
  USART_ClockInitStructure.USART_CPOL           = USART_CPOL_Low;
  USART_ClockInitStructure.USART_CPHA           = USART_CPHA_2Edge;
  USART_ClockInitStructure.USART_LastBit        = USART_LastBit_Disable;

	if (USARTx == USART1)
	{
		NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);
	
		USART_InitStructure.USART_BaudRate = 19200;
    USART_Init(USART1, &USART_InitStructure);
    USART_ClockInit(USART1, &USART_ClockInitStructure);
		USART_INTConfig(USART1, USART_INT_RDNE, ENABLE);
    USART_Cmd(USART1, ENABLE);
		USART_ClearITPendingBit(USART1, USART_INT_TRAC);
  }
	else if (USARTx == USART2)
	{
		NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);

		USART_InitStructure.USART_BaudRate = 19200;
    USART_Init(USART2, &USART_InitStructure);
    USART_ClockInit(USART2, &USART_ClockInitStructure);
		USART_INTConfig(USART2, USART_INT_RDNE, ENABLE);
    USART_Cmd(USART2, ENABLE);
		USART_ClearITPendingBit(USART2, USART_INT_TRAC);
  }
	else if (USARTx == USART3)
	{
		NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);
	
		USART_InitStructure.USART_BaudRate = 115200; // 19200
    USART_Init(USART3, &USART_InitStructure);
    USART_ClockInit(USART3, &USART_ClockInitStructure);
		USART_INTConfig(USART3, USART_INT_RDNE, ENABLE);
    USART_Cmd(USART3, ENABLE);
		USART_ClearITPendingBit(USART3, USART_INT_TRAC);
  }
	else if (USARTx == UART7)
	{
		NVIC_InitStructure.NVIC_IRQChannel = UART7_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);
	
		USART_InitStructure.USART_BaudRate = 115200; // 115200
    USART_Init(UART7, &USART_InitStructure);
    USART_ClockInit(UART7, &USART_ClockInitStructure);
		USART_INTConfig(UART7, USART_INT_RDNE, ENABLE);
    USART_Cmd(UART7, ENABLE);
		USART_ClearITPendingBit(UART7, USART_INT_TRAC);
  }
}

void UartInit(USART_Type *USARTx)
{
  UART_RCC_Config(USARTx);
  UART_GPIO_Config(USARTx);
  UART_Set(USARTx);
}

// frank
void UART_GPIO_Disable(void)
{
  GPIO_InitType GPIO_InitStruct;

	GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
//	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_DOWN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_ANALOG;

	/* Disable USART1 Rx(PA9) & Tx(PA10) */
	USART_Cmd(USART1, DISABLE);
	GPIO_InitStruct.GPIO_Pins = GPIO_Pins_9 | GPIO_Pins_10;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* Disable USART2 Rx(PA3) & Tx(PA2) */
	USART_Cmd(USART2, DISABLE);
	GPIO_InitStruct.GPIO_Pins = GPIO_Pins_2 | GPIO_Pins_3;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* Disable USART3 Rx(PB11) & Tx(PB10) */
	USART_Cmd(USART3, DISABLE);
	GPIO_InitStruct.GPIO_Pins = GPIO_Pins_10 | GPIO_Pins_11;
	GPIO_Init(GPIOB, &GPIO_InitStruct);

	/* Disable UART7 Rx(PB3) & Tx(PB4) */
	USART_Cmd(UART7, DISABLE);
	GPIO_InitStruct.GPIO_Pins = GPIO_Pins_3 | GPIO_Pins_4;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
 }

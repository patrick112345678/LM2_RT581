/**
 **************************************************************************
 * File Name    : at32f4xx_it.c
 * Description  : at32f4xx interrupt service routines.
 * Date         : 2018-01-24
 * Version      : V1.0.2
 **************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "at32f4xx_it.h"
#include "main.h"
#include "stdio.h"

/** @addtogroup USART_Printf
  * @{
  */ 

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSV_Handler exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

uint16_t systick_count=0;

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void) // frank,systick
{
	udf_Check_USART1_MAIN();
	udf_Check_USART2_MAIN();
	if(uart_wait_doneflag3 == 1)
		udf_Check_USART3_MAIN();
	//udf_Check_UART7_MAIN();
	
	systick_count++;
	systick_count %= 200;
	if (systick_count == 0) // 1 sec 10 times
	{
		udf_Systick_AMobile2();
		//udf_Systick_Schedule();
	}
}

void USART1_IRQHandler(void)
{
	if (USART_GetITStatus(USART1, USART_INT_RDNE) != RESET)
	{	
  	udf_Check_USART1_IT();
		
		//USART_ClearITPendingBit(USART1, USART_INT_RDNE);
	}
}

void USART2_IRQHandler(void)
{
	if (USART_GetITStatus(USART2, USART_INT_RDNE) != RESET)
	{	
  	udf_Check_USART2_IT();
		
		USART_ClearITPendingBit(USART2, USART_INT_RDNE);
	}
}

void USART3_IRQHandler(void)
{
	if (USART_GetITStatus(USART3, USART_INT_RDNE) != RESET)
	{	
  	udf_Check_USART3_IT();
		
		USART_ClearITPendingBit(USART3, USART_INT_RDNE);
	}
}





// Add a variable to track the index of the packet in the queue
void UART7_IRQHandler(void)
{
	if (USART_GetITStatus(UART7, USART_INT_RDNE) != RESET) 
		{
        uint16_t incomingData = USART_ReceiveData(UART7);
        buffer_write(&uartBuffer, incomingData);
        USART_ClearITPendingBit(UART7, USART_INT_RDNE);
    }
}




void TMR2_GLOBAL_IRQHandler(void)
{
	if(TMR_GetFlagStatus(TMR2, TMR_FLAG_Update) != RESET)
	{
		//RTC_CNT++;
		TMR2->STS = 0;
		
	}
}
void RTC_IRQHandler(void)
{
//	struct tm *p;
	
//	p = localtime(&now_timer);

	if (RTC_GetINTStatus(RTC_INT_PACE)!= RESET)
	{
		RTC_CNT++;
		now_timer = (u32)now_time + RTC_CNT;
//		GPIOG->OPTDT ^= GPIO_Pins_15;
		RTC_ClearINTPendingBit(RTC_INT_PACE);
	}
	
	if(MAA_flag != STATUS_REGISTRATION_COMPLETE)
	{
		MAAFLAGN3 ++;
		
		if(MAAFLAGN3 >= 3900)
		{
			log_info("MAAFLAGN3 >= 3900 Reset");
			printf("NVIC_SystemReset:11\n\r");
			NVIC_SystemReset();
		}
	}
	else
		MAAFLAGN3 = 0;
//	if((target_pos != 4 && target_pos != 2 && target_pos != 3))//若一定時間未變為leader router child 重啟模組
//	{	
//		if(Rafael_flag == 0)
//		{ 
//			Rafael_time = now_timer;
//			Rafael_flag = 1;
//		}
//		if(now_timer >= (Rafael_time + 300))
//		{
//			//RFSTART();
//			Rafael_time = 0;
//			Rafael_flag = 0;
//		}
//	}
	if(read_targetpos == 4 && (target_pos == 2 || target_pos == 3))//若是Router & child 設定ip
	{ 
//		Set_IP(&leader_ip[0],27);
//		read_targetpos = 0;
	}	
	
	//20200917
	/*
	if(MAA_flag != 3)
	{
		MAAFLAGN3 ++;
		if(MAAFLAGN3 >= 3900)
		{
			printf("NVIC_SystemReset:11\n\r");
			NVIC_SystemReset();
		}
	}
	else
		MAAFLAGN3 = 0;
	*/
	/////////ken,20191022///////////////
	/*
		if(MAA_flag = STATUS_SENT_ACK)
		{
			if((MAAFlagNot3 + 300) <= now_timer)
			{
				printf("NVIC_SystemReset:12\n\r");
				NVIC_SystemReset();
			}
		}
		*/
	//////////////////////////////////// 
//		if(RESTART_FLAG ==1) // 0211 matt key error 1hr restart
//		{
//			RESTART_COUNT++;
//			if(RESTART_COUNT == 3600)
//				NVIC_SystemReset();
//		}
		/*
		if(RE_REG == 1)  // 0211 matt register 5 min. again
		{
			RE_REG_COUNT++;
			if(RE_REG_COUNT == 300)
			{
				printf("NVIC_SystemReset:13\n\r");
				NVIC_SystemReset();
			}
		}
		else
			RE_REG_COUNT = 0;
		
		if(rememberAddressFlag == 1)
		{
			RFCOUNT++;
			sprintf(str,"RFCOUNT = %d\n\r",RFCOUNT);
			printf(str);
			if(RFCOUNT == 90)
			{
				rememberAddressFlag = 0;
				RFCOUNT = 0;
				printf("================================  rememberAddressFlag RESET  ===========================================\n\r\n\r\n\r");
			}
		}
		else 
			RFCOUNT = 0;
		if(waitNextBlockFlag == 1)
		{
			WaitBlockCount++;
			sprintf(str,"WaitBlockCount = %d\n\r",WaitBlockCount);
			printf(str);
			if(WaitBlockCount == 60)
			{
				waitNextBlockFlag = 0;
				WaitBlockCount = 0;
				printf("================================  waitNextBlockFlag RESET  ===========================================\n\r\n\r\n\r");
			}
		}
		else
			WaitBlockCount = 0;
		
		if(Key_Restart == 1)	
		{
			KeyResCount ++;
			if(KeyResCount == 300)
			{
				printf("NVIC_SystemReset:14\n\r");
				NVIC_SystemReset();
			}
		}
		else
			KeyResCount = 0;
			*/

}
/******************************************************************************/
/*                 AT32F4xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_at32f4xx_xx.s).                                            */
/******************************************************************************/


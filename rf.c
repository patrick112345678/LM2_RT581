

#include "si4463.h"
#include "Delay.h"
#include "SPI.h"
#include "rf.h"
#include "function.h"
#include "main.h"
#include <stdio.h>

 
const char *rfName = "SI4463";
 


u16	iSend, iRev;	//无线发送 接收计数
u8	sendBuf[64];	//发送缓冲区
u8	revBuf[128];	//接收缓冲区



//射频模块初始化
void RFInit( void )
{
	SPI3_Init();
 
	IO_PORT_InterFace();
	
	SI446X_RESET();
	 
	//SI446X_CONFIG_INIT();
}


//射频模块进入接收模式
void RFRxMode( void )
{
 
	SI446X_START_RX( 0, 0, PACKET_LENGTH, 0, 3, 3 ); /* 回到接收模式，继续等待信号 */
 
}


//射频模块接收数据
u8 RFRevData( u8 *buf )
{
	u8 length = 0;
	  
	if ( GPIO_ReadInputDataBit( GPIOA, GPIO_Pins_12 ) == 0x00 )//收到数据低电平中断
	{
		udf_printf("RF Received\n\r");
		
		length = SI446XReceive(revBuf);	

		RFRxMode();
	}

	if(length>0)iRev++;

	return(length);
}


u8 RFSendData( u8 *buf, u8 size )
{
	int ret = 0;
//	char strbuf[128];
//	int i;
 
//	for (i=0; i<size; i++)
//	{
//		sprintf(strbuf, "%02X ", buf[i]);
//		udf_printf(strbuf);
//	}
//	udf_printf("\n\r");

	ret = SI446XSend(buf, size);	

	Delay_ms(30);
	RFRxMode();
	
	if (ret >0)
		iSend++;

	return(ret);
}

u16 RFSendData2( u8 *buf, u16 size ) // frank
{
	u16 ret=0, ret2=0, size2, pos=0;
	char strbuf[128];
	int i;
 
  size2=size;
	
	while (size2 >0)
	{
		if (size2 >50)
		{
			ret2 = SI446XSend(&buf[pos], 50);
			udf_printf("1\n\r");
			for (i=0; i<50; i++)
			{
				sprintf(strbuf, "%02X ", buf[pos +i]);
				udf_printf(strbuf);
			}
			udf_printf("\n\r");
			
			pos+= 50;
			size2 -= 50;
		}
		else
		{
			ret2 = SI446XSend(&buf[pos], size2);
			pos += size2;
			size2=0;
			udf_printf("2\n\r");
		}
		ret += ret2;
		
		Delay_ms( 10 );
	}
	RFRxMode();

	if ( ret > 0 )
		iSend++;

	return(ret);
}

u8 RFRevData2(void)
{
	u8 length = 0;
	u8 TestRev[1024];
	int i, cnt;
	float ber;
	char strbuf[128];
	  
	if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pins_12) == 0x00)
	{
		length = SI446XReceive(TestRev);	
		RFRxMode();

    if (length >0)
		{
			cnt=0;
			for (i=0; i<length; i++)
			{
				if (TestRev[i] == 1)
					cnt++;
			}
		
			ber = (float)cnt/(float)length;
			sprintf(strbuf, "RF Received\n\rBER: %.1f (%d)\n\r", ber *100, length);
			udf_printf(strbuf);
		}
	}

	if (length>0)
		iRev++;

	return(length);
}

#include "at32f4xx.h"
#include "event.h"
#include "main.h"
#include "uart.h"
#include <stdio.h>

uint8_t event_count=1;
int Event_Notification=0;
uint8_t Event_Notification_Buff[40]={0x00, 	0x01,	0x00,	0x01,	0x00,	0x01,
																		 0x00,	0x18,	0xC4,	0x01,	0x40,	0x00,
																		 0x01,	0x01,	0x02,	0x02,	0x09,	0x0c,
																		 0x07,	0xE1,	0x07,	0x15,	0x05,	0x0b,
																		 0x2d,	0x14,	0x00,	0x80,	0x00,	0x00,
																		 0x11,	0x28};

void udf_capture_object(void)
{
	unsigned char cmdbuf[]=
	{
		0x00, 0x01 ,0x00, 0x01, 0x00, 0x01,
		0x00, 0x2A,
		0xc4, 0x01, 0x40, 0x00,
		0x01, 0x02, 
		0x02, 0x04,
		0x12, 0x00, 0x08,
		0x09, 0x06, 0x00, 0x00, 0x01, 0x00, 0x00, 0xFF,
		0x0F, 0x02,
		0x12, 0x00, 0x00,
		0x02, 0x04,
		0x12, 0x00, 0x01,
		0x09, 0x06, 0x00, 0x00, 0x60, 0x0B, 0x00, 0xFF,
		0x0F, 0x02,
		0x12, 0x00, 0x00
	};


	unsigned int write_len;
	int i;
	write_len=50;
	cmdbuf[10] = uart_read_data2[10];
	printf("Send time event\n\r");
	for(i=0;i<write_len;i++)
	{
		ucMeterPacket[i]=cmdbuf[i];
		USART_SendData(USART2, ucMeterPacket[i]); // stay for test
		while (!(USART2->STS & USART_FLAG_TXE));
		
		printf("%02X ", ucMeterPacket[i]);

	}
	printf("\n\r");	
}

void udf_capture_period(void)
{
	unsigned char cmdbuf[]=
	{
		0x00, 0x01, 0x00, 0x01, 0x00, 0x01,
		0x00, 0x09,
		0xC4, 0x01, 0x45, 0x00,
		06,
		0x00, 0x00, 0x00, 0x00
	};


	unsigned int write_len;
	int i;
	write_len=17;
	cmdbuf[10] = uart_read_data2[10];
	printf("Send time event\n\r");
	for(i=0;i<write_len;i++)
	{
		ucMeterPacket[i]=cmdbuf[i];
		USART_SendData(USART2, ucMeterPacket[i]); // stay for test
		while (!(USART2->STS & USART_FLAG_TXE));
		
		printf("%02X ", ucMeterPacket[i]);
	}
	printf("\n\r");	
}

void udf_get_time_event(void)
{
	unsigned char cmdbuf[]=
	{
		0x00, 0x01, 0x00, 0x01, 0x00, 0x01,
		0x00, 0x18,
		0xC4, 0x01, 0x40, 0x00,   
		0x01, 0x01,		
		0x02, 0x02, 
		0x09, 0x0c, 0x07, 0xDF, 0x0B, 0x14, 0x05, 0x0C, 0x35, 0x00, 0x00, 0x80, 0x00, 0x00, 0x11, 0x0A
	};
	unsigned int write_len;
	int i;
	write_len=32;
	for(i=18;i<26;i++)
		cmdbuf[i]=uart_read_data2[i+26];
	cmdbuf[10] = uart_read_data2[10];
	printf("Send time event\n\r");
	for(i=0;i<write_len;i++)
	{
		ucMeterPacket[i]=cmdbuf[i];
		USART_SendData(USART2, ucMeterPacket[i]); // stay for test
		while (!(USART2->STS & USART_FLAG_TXE));
		
		printf("%02X ", ucMeterPacket[i]);
	}
	printf("\n\r");	
}

void udf_event_notification(uint8_t *meter_data)
{
	int i;
	uint8_t tag[12],pt[1024];
	// Replace IV
			for (i=0; i<4; i++)
				tpc_s_iv[8+i] = meter_data[14+i];
		
			// Replace Tag
			for (i=0; i<12; i++)
				tag[i] = meter_data[45+i];
			printf("\r\nGET Event Notification\r\n");
			Event_Notification=1;
			udf_AES_GCM_Decrypt(tpc_guk, tpc_gcm_ak, tpc_s_iv, (uint8_t *)&meter_data[18], tag, &pt[0], 27, 17);
			
			printf("event notification=");
			for(i=0;i<27;i++)
			{
				printf("%02x",pt[i]);
				printf(" ");
			}
			printf("\r\n");
			printf("=================================================\n\r");
			Event_Notification_Buff[18]=pt[3];
			Event_Notification_Buff[19]=pt[4];
			Event_Notification_Buff[20]=pt[5];
			Event_Notification_Buff[21]=pt[6];
			Event_Notification_Buff[22]=pt[7];
			Event_Notification_Buff[23]=pt[8];
			Event_Notification_Buff[24]=pt[9];
			Event_Notification_Buff[25]=pt[10];
			Event_Notification_Buff[26]=pt[11];
			Event_Notification_Buff[27]=pt[12];
			Event_Notification_Buff[28]=pt[13];
			Event_Notification_Buff[29]=pt[14];
}

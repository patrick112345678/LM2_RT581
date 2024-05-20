#include "at32f4xx.h"
#include "eeprom.h"
#include "main.h"

#define computing_time 3600

uint8_t eeprom_data[510];
uint8_t response_buf[510];
uint8_t time_buf[4];

void eeprom_save_data(long data,long date)
{
	int RC;
	uint16_t tmp;
	
	tmp=RC_value();
	
	if(tmp==0x8000)
	{
		RC=1;
		check_block(RC,data,date);
	}
	else
	{
		RC=RC_value();
		
		if(RC==0x0373)
		{
			RC=1;
		}
		
		check_block(RC,data,date);
	}
}

void check_block(uint16_t RC_flag,long data,long date)
{
	uint32_t address,data_tmp=0,date_tmp=0;
//	uint16_t RC_tmp=0;
//	uint8_t RC[2];
	int flag_tmp;
	
	if(RC_flag>756)
	{
		block_flag(7);
		flag_tmp=RC_flag-757;
		
	  address=Block7+(flag_tmp*4);
		data_tmp=longtobyteto32(data);
		eeprom_write32(address,data_tmp);
		
		if(RC_flag==757)
		{
			date_tmp=longtobyteto32(date);
			eeprom_write32(Block7_time,date_tmp);
		}
	}
	else if(RC_flag>630)
	{
		block_flag(6);
		flag_tmp=RC_flag-631;
		
		address=Block6+(flag_tmp*4);
		data_tmp=longtobyteto32(data);
		eeprom_write32(address,data_tmp);
		
		if(RC_flag==631)
		{
			date_tmp=longtobyteto32(date);
			eeprom_write32(Block6_time,date_tmp);
		}
	}
	else if(RC_flag>504)
	{
		block_flag(5);
		flag_tmp=RC_flag-505;
		
		address=Block5+(flag_tmp*4);
		data_tmp=longtobyteto32(data);
		eeprom_write32(address,data_tmp);
		
		if(RC_flag==505)
		{
			date_tmp=longtobyteto32(date);
			eeprom_write32(Block5_time,date_tmp);
		}
	}
	else if(RC_flag>378)
	{
		block_flag(4);
		flag_tmp=RC_flag-379;
		
		address=Block4+(flag_tmp*4);
		data_tmp=longtobyteto32(data);
		eeprom_write32(address,data_tmp);
		
		if(RC_flag==379)
		{
			date_tmp=longtobyteto32(date);
			eeprom_write32(Block4_time,date_tmp);
		}
	}
	else if(RC_flag>252)
	{
		block_flag(3);
		flag_tmp=RC_flag-253;
		
		address=Block3+(flag_tmp*4);
		data_tmp=longtobyteto32(data);
		eeprom_write32(address,data_tmp);
			
		if(RC_flag==253)
		{
			date_tmp=longtobyteto32(date);
			eeprom_write32(Block3_time,date_tmp);
		}
	}
	else if(RC_flag>126)
	{
		block_flag(2);
		flag_tmp=RC_flag-127;
		
		address=Block2+(flag_tmp*4);
		data_tmp=longtobyteto32(data);
		eeprom_write32(address,data_tmp);
		
		if(RC_flag==127)
		{
			date_tmp=longtobyteto32(date);
			eeprom_write32(Block2_time,date_tmp);
		}
	}
	else
	{
		block_flag(1);
		flag_tmp=RC_flag-1;
		
		address=Block1+(flag_tmp*4);
		data_tmp=longtobyteto32(data);
		eeprom_write32(address,data_tmp);
		
		if(RC_flag==1)
		{
			date_tmp=longtobyteto32(date);
			eeprom_write32(Block1_time,date_tmp);
		}
	}
	
	RC_flag++;
	RC_write(RC_flag);
}

void block_flag(uint8_t value)
{
#if 0 // for arter	
	uint8_t TB,FB;
	
	DATA_EEPROM_Unlock();
	while(FLASH_GetStatus()==FLASH_BUSY);
	TB=*(__IO uint32_t*)(total_Block);	
	while(FLASH_GetStatus()==FLASH_BUSY);
	FB=*(__IO uint32_t*)(First_Block);	
	DATA_EEPROM_Lock();
	
	switch(value)
	{
		case 1:
				
      if(TB==0x80)
			{
			  eeprom_write(total_Block,value);
				eeprom_write(First_Block,value);
				eeprom_write(checksum,0X33);
			}
			 
      if(FB!=2 && TB==7)			
        eeprom_write(First_Block,2);
			
			break;
		case 2:
			
			if(TB<7 && TB!=2)
			  eeprom_write(total_Block,value);
			if(TB==7 && FB!=3)
				eeprom_write(First_Block,3);
			
			
			break;
		case 3:
			
		  if(TB<7 && TB!=3)
			  eeprom_write(total_Block,value);
			if(TB==7 && FB!=4)
				eeprom_write(First_Block,4);
			
			break;
		case 4:
			
			if(TB<7 && TB!=4)
			  eeprom_write(total_Block,value);
			if(TB==7 && FB!=5)
				eeprom_write(First_Block,5);
			
			break;
    case 5:
			
			if(TB<7 && TB!=5)
			  eeprom_write(total_Block,value);
			if(TB==7 && FB!=6)
				eeprom_write(First_Block,6);
			
			break;
		case 6:
			
		  if(TB<7 && TB!=6)
			  eeprom_write(total_Block,value);
			if(TB==7 && FB!=7)
				eeprom_write(First_Block,7);
			
			break;
    case 7:		
  		if(FB==7 && FB!=1)
				eeprom_write(First_Block,1);
  		if(TB<7  && TB!=7)
			  eeprom_write(total_Block,value);
			
			break;			
	}
#endif	
}

//====================================================write

void eeprom_write(uint32_t address,uint8_t data)
{
#if 0 // for arter	
	if(IS_FLASH_DATA_ADDRESS(address))
	{
		DATA_EEPROM_Unlock();
		
		while(FLASH_GetStatus()!=FLASH_COMPLETE);
		DATA_EEPROM_FastProgramByte(address, data);
		
    DATA_EEPROM_Lock();
	}
#endif
}

void eeprom_write16(uint32_t address,uint16_t data)
{
#if 0 // for arter
	if(IS_FLASH_DATA_ADDRESS(address))
	{
		DATA_EEPROM_Unlock();
		
		while(FLASH_GetStatus()!=FLASH_COMPLETE);
		DATA_EEPROM_FastProgramHalfWord(address, data);
		
    DATA_EEPROM_Lock();
	}
#endif
}

void eeprom_write32(uint32_t address,long data)
{
#if 0 // for arter	
	if(IS_FLASH_DATA_ADDRESS(address))
	{
		DATA_EEPROM_Unlock();
		
		while(FLASH_GetStatus()!=FLASH_COMPLETE);
		DATA_EEPROM_FastProgramWord(address, data);
		
    DATA_EEPROM_Lock();
	}
#endif
}

uint16_t RC_write(uint16_t RC)
{
	uint8_t tmp[2]={0x00};
	uint16_t RC_new;
	
	tmp[0] = RC &0xff;
	tmp[1] = (RC >>8) &0xff;
	
	RC_new=(tmp[0] &0x00ff) | ((tmp[1] <<8) &0xff00);
	
	eeprom_write16(Recodes_In_Last_Block,RC_new);
	
	return RC_new;
	
}

uint16_t send_data_flag_write(int RC)
{
	uint8_t tmp[2]={0x00};
	uint16_t RC_new;
	
	tmp[0]=RC&0xff;
	tmp[1]=RC>>8&0xff;
	
	RC_new=(tmp[0]&0x00ff) | (tmp[1]<<8&0xff00);
	
	eeprom_write16(send_data_flag,RC_new);
	
	return RC_new;
	
}


//====================================================Digital Convert

uint32_t longtobyteto32(long value)
{
	uint32_t tmp=0;
	//uint8_t i;
	uint8_t long_byte_data[4]={0x00};
	
	long_byte_data[0]=value & 0xff;
	long_byte_data[1]=(value>>8) & 0xff;
	long_byte_data[2]=(value>>16) & 0xff;
	long_byte_data[3]=(value>>24) & 0xff;
	
	if(long_byte_data[0]==0x00 && long_byte_data[1]==0x00 \
		&& long_byte_data[2]==0x00 && long_byte_data[3]==0x00 )
  {
	  long_byte_data[0]=0xff;
		long_byte_data[1]=0xff;
		long_byte_data[2]=0xff;
		long_byte_data[3]=0xff;
	}
	
	tmp=(long_byte_data[0]&0x000000ff)|(long_byte_data[1]<<8&0x0000ff00) \
	   |(long_byte_data[2]<<16&0x00ff0000) |(long_byte_data[3]<<24&0xff000000);
			
	return tmp;
}


uint16_t longtobyteto16(long value)
{
	uint32_t tmp=0;
//	uint8_t i;
	uint8_t long_byte_data[2]={0x00};
	
	long_byte_data[0]=value & 0xff;
	long_byte_data[1]=(value>>8) & 0xff;
	
	tmp=(long_byte_data[0]&0x00ff)|(long_byte_data[1]<<8&0xff00);
			
	return tmp;
}

uint8_t longtobyteto8(long value)
{
	uint32_t tmp=0;
//	uint8_t i;
	uint8_t long_byte_data[1];
	
	long_byte_data[0]=value & 0xff;
	
	tmp=(long_byte_data[0]&0xff);
			
	return tmp;	
}

//====================================================read

long eeprom_read_data(long index , long count)
{
	//uint32_t index_address,count_address;
  int	data_tmp,i,count_flag,length;
	
	count_flag=0;length=0;
	while(1)
	{
	      if(index>756)
				{
					data_tmp=index-757;
					eeprom_read(Block7+(data_tmp*4),4);
					
					for(i=0; i<4; i++)
					{
						response_buf[length++]=eeprom_data[i];
					}	
				}
				else if(index>630)
				{
					data_tmp=index-631;
					eeprom_read(Block6+(data_tmp*4),4);
					
					for(i=0; i<4; i++)
					{
						response_buf[length++]=eeprom_data[i];
					}	
				}
				else if(index>504)
				{
					data_tmp=index-505;
					eeprom_read(Block5+(data_tmp*4),4);
					
					for(i=0; i<4; i++)
					{
						response_buf[length++]=eeprom_data[i];
					}	
				}
				else if(index>378)
				{
					data_tmp=index-379;
					eeprom_read(Block4+(data_tmp*4),4);
					
					for(i=0; i<4; i++)
					{
						response_buf[length++]=eeprom_data[i];
					}	
				}
				else if(index>252)
				{
					data_tmp=index-253;
					eeprom_read(Block3+(data_tmp*4),4);
					
					for(i=0; i<4; i++)
					{
						response_buf[length++]=eeprom_data[i];
					}	
				}
				else if(index>126)
				{
					data_tmp=index-127;
					eeprom_read(Block2+(data_tmp*4),4);
					
					for(i=0; i<4; i++)
					{
						response_buf[length++]=eeprom_data[i];
					}	
					
				}
				else
				{
		
					data_tmp=index-1;
					eeprom_read(Block1+(data_tmp*4),4);
					
					for(i=0; i<4; i++)
					{
						response_buf[length++]=eeprom_data[i];
					}	
				}
				
				index++;
				count_flag++;
				
				if(count_flag==count)
					break;
	}
	

	
		
	return length;
	
	
}



void read_time(long index)
{
	int count;
	long time;
	
	count=0; time=0;
  if(index>756)
	{
		eeprom_read(Block7_time,4);
	  time=(eeprom_data[0]&0x000000ff)|(eeprom_data[1]<<8&0x0000ff00) \
	    |(eeprom_data[2]<<16&0x00ff0000) |(eeprom_data[3]<<24&0xff000000);
		
		count=index-756;
		
		time=(time-computing_time)+(count*computing_time);
		
		time_buf[0]=time & 0xff;
	  time_buf[1]=(time>>8) & 0xff;
	  time_buf[2]=(time>>16) & 0xff;
	  time_buf[3]=(time>>24) & 0xff;
		
	}
	else if(index>630)
	{
		eeprom_read(Block6_time,4);
	  time=(eeprom_data[0]&0x000000ff)|(eeprom_data[1]<<8&0x0000ff00) \
	    |(eeprom_data[2]<<16&0x00ff0000) |(eeprom_data[3]<<24&0xff000000);
		
		count=index-630;
		
		time=(time-computing_time)+(count*computing_time);
		
		time_buf[0]=time & 0xff;
	  time_buf[1]=(time>>8) & 0xff;
	  time_buf[2]=(time>>16) & 0xff;
	  time_buf[3]=(time>>24) & 0xff;
  }		
  else if(index>504)
	{
		eeprom_read(Block5_time,4);
	  time=(eeprom_data[0]&0x000000ff)|(eeprom_data[1]<<8&0x0000ff00) \
	    |(eeprom_data[2]<<16&0x00ff0000) |(eeprom_data[3]<<24&0xff000000);
		
		count=index-504;
		
		time=time+(count*computing_time);
		
		time_buf[0]=time & 0xff;
	  time_buf[1]=(time>>8) & 0xff;
	  time_buf[2]=(time>>16) & 0xff;
	  time_buf[3]=(time>>24) & 0xff;
  }
	else if(index>378)
	{
		eeprom_read(Block4_time,4);
	  time=(eeprom_data[0]&0x000000ff)|(eeprom_data[1]<<8&0x0000ff00) \
	    |(eeprom_data[2]<<16&0x00ff0000) |(eeprom_data[3]<<24&0xff000000);
		
		count=index-378;
		
		time=(time-computing_time)+(count*computing_time);
		
		time_buf[0]=time & 0xff;
	  time_buf[1]=(time>>8) & 0xff;
	  time_buf[2]=(time>>16) & 0xff;
	  time_buf[3]=(time>>24) & 0xff;
  }
	else if(index>252)
	{
		eeprom_read(Block3_time,4);
	  time=(eeprom_data[0]&0x000000ff)|(eeprom_data[1]<<8&0x0000ff00) \
	    |(eeprom_data[2]<<16&0x00ff0000) |(eeprom_data[3]<<24&0xff000000);
		
		count=index-252;
		
		time=(time-computing_time)+(count*computing_time);
		
		time_buf[0]=time & 0xff;
	  time_buf[1]=(time>>8) & 0xff;
	  time_buf[2]=(time>>16) & 0xff;
	  time_buf[3]=(time>>24) & 0xff;
  }
	else if(index>126)
	{
		eeprom_read(Block2_time,4);
	  time=(eeprom_data[0]&0x000000ff)|(eeprom_data[1]<<8&0x0000ff00) \
	    |(eeprom_data[2]<<16&0x00ff0000) |(eeprom_data[3]<<24&0xff000000);
		
		count=index-126;
		
		time=(time-computing_time)+(count*computing_time);
		
		time_buf[0]=time & 0xff;
	  time_buf[1]=(time>>8) & 0xff;
	  time_buf[2]=(time>>16) & 0xff;
	  time_buf[3]=(time>>24) & 0xff;
  }
	else 
	{
		eeprom_read(Block1_time,4);
	  time=(eeprom_data[0]&0x000000ff)|(eeprom_data[1]<<8&0x0000ff00) \
	    |(eeprom_data[2]<<16&0x00ff0000) |(eeprom_data[3]<<24&0xff000000);
		
		count=index;
		
		time=(time-computing_time)+(count*computing_time);
		
		time_buf[0]=time & 0xff;
	  time_buf[1]=(time>>8) & 0xff;
	  time_buf[2]=(time>>16) & 0xff;
	  time_buf[3]=(time>>24) & 0xff;
  }
	
}

long total_count(int RC)
{
	uint8_t total_block;
	long RC_new,total_count;
	
	eeprom_read(total_Block,1);
	total_block=eeprom_data[0];
	RC_new=RC%126;
	if(RC_new==0)
		RC_new=126;
	
	total_count=((total_block-1)*126)+RC_new;
	
	return total_count;
		
}




void eeprom_read(uint32_t Address ,long length)
{
#if 0 // for arter	
	uint32_t tmp=0;
	int i;

	if(IS_FLASH_DATA_ADDRESS(Address))
	{
		DATA_EEPROM_Unlock();
		
		for(i=0; i< length; i++)
		{
			while(FLASH_GetStatus()==FLASH_BUSY);
		  tmp=*(__IO uint32_t*)(Address+i);
			eeprom_data[i]=tmp;
		}
		DATA_EEPROM_Lock();
	}
#endif	
}


uint16_t RC_value(void)
{
	uint16_t tmp1=0;
	
#if 0 // for arter	
	DATA_EEPROM_Unlock();
	
	for(i=0; i< 2; i++)
	{
		while(FLASH_GetStatus()==FLASH_BUSY);
		tmp[i]=*(__IO uint32_t*)(Recodes_In_Last_Block+i);
	}
		
	DATA_EEPROM_Lock();
	
	tmp1=(tmp[0]&0x00ff)|(tmp[1]<<8&0xff00);
#endif
	
	return tmp1;
}


uint16_t read_send_data_flag(void)
{
	uint16_t tmp1=0;

#if 0 // for arter	
	DATA_EEPROM_Unlock();
	
	for(i=0; i< 2; i++)
	{
		while(FLASH_GetStatus()==FLASH_BUSY);
		tmp[i]=*(__IO uint32_t*)(send_data_flag+i);
	}
		
	DATA_EEPROM_Lock();
	
	tmp1=(tmp[0]&0x00ff)|(tmp[1]<<8&0xff00);
#endif

	return tmp1;
}

//====================================================

void eeprom_init(void)
{
	//load_file
	eeprom_write(checksum,0x80);
	eeprom_write32(Total_Liter,0x80000000);
	eeprom_write(First_Block,0x80);
	eeprom_write(total_Block,0x80);
	eeprom_write16(Recodes_In_Last_Block,0x8000);
	eeprom_write16(send_data_flag,0x8000);
	
	//event
	eeprom_write(event_checksum,0x80);
	eeprom_write(event_total,0x80);
	eeprom_write(event_idx_first,0x80);
	eeprom_write(event_idx_last,0x80);
	
}




//==================================================== 

/*EVENT*/

void eeprom_save_event(long date , uint8_t number)
{
	int total,idx_first,idx_last,checksum_value;
	long date_tmp;
	
	
	eeprom_read(event_total,1);
	total=eeprom_data[0];
	
	if(total==0x80)
		total=1;
		
		
	eeprom_read(event_idx_last,1);
	idx_last=eeprom_data[0];
	if(idx_last==0x80)
	{
		idx_last=1;
	}
	else if(idx_last==87)
	{
		idx_last=1;
	}
	
	
	eeprom_read(event_checksum,1);
	checksum_value=eeprom_data[0];
	if(checksum_value!=0x33)
	{
		eeprom_write(event_checksum,0X33);
	}
	
	
	date_tmp=longtobyteto32(date);
	
	eeprom_write(event_index+((idx_last-1)*6),idx_last);
	eeprom_write32(event_time+((idx_last-1)*6),date_tmp);
	eeprom_write(event_number+((idx_last-1)*6),number);
	
	eeprom_read(event_idx_first,1);
	idx_first=eeprom_data[0];
	if(idx_first==0x80 && idx_last>0)
	{
		eeprom_write(event_idx_first,1);
	}
	
  if(total==86)
	{
		if(idx_last==86)
		{
			idx_first=1;
		}
		else
		{
			idx_first=idx_last+1;
		}
		
		eeprom_write(event_idx_first,idx_first);
	}
	
	idx_last++;
	eeprom_write(event_idx_last,idx_last);
	
	if(total<86)
	{
		eeprom_write(event_total,idx_last-1);
	}
	
}


// frank
void udf_EEP_Init(void)
{
  GPIO_InitType GPIO_InitStruct;
  I2C_InitType I2C_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_GPIOB, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1PERIPH_I2C1, ENABLE);
	
	// GPIO
	GPIO_InitStruct.GPIO_Pins = GPIO_Pins_6 | GPIO_Pins_7;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;
	GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* I2C1 Init */
  I2C_InitStructure.I2C_BitRate = 100000;
  I2C_InitStructure.I2C_Mode = I2C_Mode_I2CDevice;
  I2C_InitStructure.I2C_FmDutyCycle = I2C_FmDutyCycle_2_1;
  I2C_InitStructure.I2C_OwnAddr1 = 0xff;
  I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
  I2C_InitStructure.I2C_AddrMode = I2C_AddrMode_7bit;
  I2C_Init(I2C1, &I2C_InitStructure);

  I2C_Cmd(I2C1, ENABLE);
}

void udf_EEP_BufferRead(uint8_t dev_sel, uint32_t data_addr, uint8_t *data_buffer, uint32_t data_len)
{
  uint32_t i;
	uint8_t dev_sel2;
	
	if ((data_addr >>16) != 0)
		dev_sel2 = dev_sel |0x02; // for 1MB EEPROM
	else
		dev_sel2 = dev_sel;

	Delay2(5);

  /* Enable I2C acknowledgement if it is already disabled by other function */
  I2C_AcknowledgeConfig(I2C1, ENABLE);

  /*----- Transmission -----*/
  /* Send I2C START condition */
  I2C_GenerateSTART(I2C1, ENABLE);
  while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_START_GENERATED)) ; /* EV5 */
  
  /* Send Device Select Code for write */
  I2C_Send7bitAddress(I2C1, dev_sel2, I2C_Direction_Transmit);
  while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_ADDRESS | I2C_EVENT_MASTER_TRANSMITTER)) ; /* EV6 */

  if (dev_sel == EEP_C256_SEL) // EEPROM
  {
		/* Send Most significant address byte */
		I2C_SendData(I2C1, (unsigned char)(data_addr >>8));
		while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_DATA_TRANSMITTED)) ; /* EV8-2 */
	}

  /* Send Least significant address byte */
  I2C_SendData(I2C1, (unsigned char)data_addr);
  while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_DATA_TRANSMITTED)) ; /* EV8-2 */

  /*----- Reception -----*/
  /* Send I2C Re-STRAT condition */
  I2C_GenerateSTART(I2C1, ENABLE);
  while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_START_GENERATED)) ; /* EV5 */
  
  /* Send Device Select Code for read */
  I2C_Send7bitAddress(I2C1, dev_sel2, I2C_Direction_Receive);
  while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_ADDRESS_WITH_RECEIVER)) ; /* EV6 */

  for (i=0; i<data_len; i++)
  {
    /* Store received data */
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_DATA_RECEIVED)) ; /* EV7 */
    *data_buffer++ = I2C_ReceiveData(I2C1);

    if (i == (data_len -1))
		{
    	/* Disable I2C acknowledgement */
    	I2C_AcknowledgeConfig(I2C1, DISABLE);
  
    	/* Send I2C STOP Condition */
    	I2C_GenerateSTOP(I2C1, ENABLE);
		}
  }
}

void udf_EEP_PageWrite(uint8_t dev_sel, uint32_t data_addr, uint8_t *data_buffer, uint32_t data_len)
{
	uint32_t i;
 	uint8_t data_byte, dev_sel2;

	if ((data_addr >>16) != 0)
		dev_sel2 = dev_sel |0x02;
	else
		dev_sel2 = dev_sel;
		
	Delay2(5);

 	/* Send I2C START condition */
 	I2C_GenerateSTART(I2C1, ENABLE);
 	while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_START_GENERATED)) ; /* EV5 */

 	/* Send Device Select Code for write */
 	I2C_Send7bitAddress(I2C1, dev_sel2, I2C_Direction_Transmit);
 	while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_ADDRESS | I2C_EVENT_MASTER_TRANSMITTER)) ; /* EV6 */

  if (dev_sel == EEP_C256_SEL) // EEPROM
  {
		/* Send Most significant address byte */
		I2C_SendData(I2C1, (unsigned char)(data_addr >>8));
		while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_DATA_TRANSMITTED)) ; /* EV8-2 */
	}

 	/* Send Least significant address byte */
 	I2C_SendData(I2C1, (unsigned char)data_addr);
 	while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_DATA_TRANSMITTED)) ; /* EV8-2 */

 	/* Send Device data */
 	for (i=0; i<data_len; i++)
 	{
   	data_byte = *data_buffer++;
   	I2C_SendData(I2C1, data_byte);
   	while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_DATA_TRANSMITTING)) ; /* EV8 */
 	}
  
 	/* Send I2C STOP Condition */
 	I2C_GenerateSTOP(I2C1, ENABLE);
}

void udf_EEP_BufferWrite(uint8_t dev_sel, uint32_t data_addr, uint8_t *data_buffer, uint32_t data_len)
{
 	unsigned int NumOfPage=0, NumOfSingle=0, AddrInPage=0, SpaceInPage=0;
	unsigned char SpaceStatus=0;

	// get parameters for page
 	AddrInPage = data_addr % EEP_C256_PSIZE;
 	if (AddrInPage >0) 
 	{
   	SpaceInPage = EEP_C256_PSIZE - AddrInPage;

		if (data_len > SpaceInPage)
		{
   		data_len -= SpaceInPage;
			SpaceStatus=1; // over space
		}
 	}

  NumOfPage =  data_len / EEP_C256_PSIZE;
  NumOfSingle = data_len % EEP_C256_PSIZE;

	// write data
  if (SpaceStatus != 0)
  {  
    udf_EEP_PageWrite(dev_sel, data_addr, data_buffer, SpaceInPage);
    data_addr += SpaceInPage;
    data_buffer += SpaceInPage;
  } 

  while (NumOfPage)
  {
    udf_EEP_PageWrite(dev_sel, data_addr, data_buffer, EEP_C256_PSIZE);
    data_addr +=  EEP_C256_PSIZE;
    data_buffer += EEP_C256_PSIZE;
		NumOfPage--;
  }

  if(NumOfSingle!=0)
  {
	  udf_EEP_PageWrite(dev_sel, data_addr, data_buffer, NumOfSingle);
  }
}

void EEP_GPIO_Disable(void)
{
  GPIO_InitType GPIO_InitStruct;

  I2C_Cmd(I2C1, DISABLE);

	GPIO_InitStruct.GPIO_Pins = GPIO_Pins_6 | GPIO_Pins_7;
	GPIO_InitStruct.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_ANALOG;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
}

unsigned char udf_BCD_to_HEX(unsigned char bcdbuf)
{
  unsigned char tmpbuf;

	tmpbuf=(((bcdbuf >>4) &0xf) *10) + (bcdbuf &0xf);

  return tmpbuf;
}

unsigned char udf_HEX_to_BCD(unsigned char hexbuf)
{
  unsigned char tmpbuf;

	tmpbuf=((hexbuf /10) *16) + (hexbuf %10);

  return tmpbuf;
}

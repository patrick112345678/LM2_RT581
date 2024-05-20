/******************** (C) COPYRIGHT tongxinmao.com ***************************
* 文件名		: SPI.C
* 作者   		: tcm123@126.com
* 创建日期  	: 2016.3.8
* 描述			: SPI驱动文件 
* 版本			: V1.0
* 历史记录  	: 暂无
********************************************************************************/
#include "at32f4xx_spi.h"
#include "rf.h"

/*******************************************************************************
* Function Name  : SPI_FLASH_Init
* Description    : Initializes the peripherals used by the SPI FLASH driver.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void SPI3_Init(void)
{
    SPI_InitType  SPI_InitStructure;
    GPIO_InitType GPIO_InitStructure;

    SPI_I2S_Reset(SPI3);

    RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_GPIOB, ENABLE );
    RCC_APB1PeriphClockCmd(RCC_APB1PERIPH_SPI3, ENABLE);
       
    /* Configure SPI pins: SCK, MISO and MOSI */
    GPIO_InitStructure.GPIO_Pins = GPIO_Pins_3 | GPIO_Pins_5;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
		
    GPIO_InitStructure.GPIO_Pins = GPIO_Pins_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    /* SPI configuration */
    SPI_InitStructure.SPI_TransMode = SPI_TRANSMODE_FULLDUPLEX;
    SPI_InitStructure.SPI_Mode = SPI_MODE_MASTER;
    SPI_InitStructure.SPI_FrameSize = SPI_FRAMESIZE_8BIT;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_LOW;//SPI_CPOL_HIGH;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1EDGE;
    SPI_InitStructure.SPI_NSSSEL = SPI_NSSSEL_SOFT;
    SPI_InitStructure.SPI_MCLKP = SPI_MCLKP_2;//SPI_MCLKP_256;
    SPI_InitStructure.SPI_FirstBit = SPI_FIRSTBIT_MSB;
    SPI_InitStructure.SPI_CPOLY = 7;
		
    SPI_Init(SPI3, &SPI_InitStructure);
    SPI_Enable(SPI3, ENABLE);
}



u8 SPI_ExchangeByte( u8 input )
{
	/* Loop while DR register in not emplty */
  while(SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_TE) == RESET);

  /* Send byte through the SPI1 peripheral */
  SPI_I2S_TxData(SPI3, input);

  /* Wait to receive a byte */
  while(SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_RNE) == RESET);

  /* Return the byte read from the SPI bus */
  return SPI_I2S_RxData(SPI3);	
}


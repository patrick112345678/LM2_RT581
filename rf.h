
#ifndef __RF_H__
#define	__RF_H__

#define RF_SI4463   


extern const char *rfName;
extern u16	iSend, iRev;

extern u8	sendBuf[64];
extern u8	revBuf[128];


void SPI3_Init(void);
u8 RFSendData( u8 *buf, u8 size );
u16 RFSendData2( u8 *buf, u16 size ); // frank
u8 RFRevData( u8 *buf );
u8 RFRevData2( void );
void RFRxMode( void );
void RFInit( void );

#endif

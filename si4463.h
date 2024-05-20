#ifndef _SI446X_H_
#define _SI446X_H_

#include "at32f4xx.h"

#define Uint8   unsigned char
#define Uint16  unsigned int
#define uchar   unsigned char
#define u8      unsigned char

#define  PACKET_LENGTH      0 //0-64, if = 0: variable mode, else: fixed mode

typedef unsigned char  INT8U;
typedef signed   char  INT8S;
typedef unsigned int   INT16U;
typedef signed   int   INT16S;
typedef unsigned long  INT32U;
typedef signed   long  INT32S;

void ByteSend(u8 src);
u8 ByteRead(void);
void SI446X_WAIT_CTS( void );


void SI446X_TX_FIFO_RESET( void );
void SI446X_RX_FIFO_RESET( void );

/*reset the SI446x device*/
void SI446X_RESET( void );
void SI446X_POWER_UP( INT32U f_xtal );
/*write data to TX fifo*/
void SI446X_W_TX_FIFO( INT8U *txbuffer, INT8U size );

/*start TX command*/
void SI446X_START_TX( INT8U channel, INT8U condition, INT16U tx_len );

void SI446X_GPIO_CONFIG( INT8U G0, INT8U G1, INT8U G2, INT8U G3,
                         INT8U IRQ, INT8U SDO, INT8U GEN_CONFIG );

void SI446X_CONFIG_INIT( void );
void SI446X_CONFIG_INIT_CHARLES(INT8U *CONFIG_table);
void SI446X_START_RX( INT8U channel, INT8U condition, INT16U rx_len,
                      INT8U n_state1, INT8U n_state2, INT8U n_state3 );

u8 SI446XSend(u8 *buf,u8 size);
u16 SI446XSend2(u8 *buf, u16 size); // frank
u8 SI446XReceive(u8 *buf);

void SI446X_SEND_PACKET( INT8U *txbuffer, INT8U size, INT8U channel, INT8U condition );
void SI446X_SEND_PACKET2(INT8U *txbuffer, INT16U size, INT8U channel, INT8U condition); // frank
void SI446X_INT_STATUS( INT8U *buffer );
void IO_PORT_InterFace(void);
void SPI3_Init(void);
void SI446X_PART_INFO( INT8U *buffer );

INT8U SI446X_READ_PACKET( INT8U *buffer );
void SI446X_RSSI_INFO( uint8_t *buffer );//	 
/*
=================================================================================
----------------------------PROPERTY fast setting macros-------------------------
=================================================================================
*/
// GOLBAL(0x00)
#define GLOBAL_XO_TUNE( x )                 SI446X_SET_PROPERTY_1( 0x0000, x )
#define GLOBAL_CLK_CFG( x )                 SI446X_SET_PROPERTY_1( 0x0001, x )
#define GLOBAL_LOW_BATT_THRESH( x )         SI446X_SET_PROPERTY_1( 0x0002, x )
#define GLOBAL_CONFIG( x )                  SI446X_SET_PROPERTY_1( 0x0003, x )
#define GLOBAL_WUT_CONFIG( x )              SI446X_SET_PROPERTY_1( 0x0004, x )
#define GLOBAL_WUT_M_15_8( x )              SI446X_SET_PROPERTY_1( 0x0005, x )
#define GLOBAL_WUT_M_7_0( x )               SI446X_SET_PROPERTY_1( 0x0006, x )
#define GLOBAL_WUT_R( x )                   SI446X_SET_PROPERTY_1( 0x0007, x )
#define GLOBAL_WUT_LDC( x )                 SI446X_SET_PROPERTY_1( 0x0008, x )
#define GLOBAL_WUT_CAL( x )                 SI446X_SET_PROPERTY_1( 0x0009, x )

// INT_CTL(0x01)
#define INT_CTL_ENABLE( x )                 SI446X_SET_PROPERTY_1( 0x0100, x )
#define INT_CTL_PH_ENABLE( x )              SI446X_SET_PROPERTY_1( 0x0101, x )
#define INT_CTL_MODEM_ENABLE( x )           SI446X_SET_PROPERTY_1( 0x0102, x )
#define INT_CTL_CHIP_ENABLE( x )            SI446X_SET_PROPERTY_1( 0x0103, x )

//group 0x02, FRR_CTL
#define FRR_CTL_A_MODE( x )                 SI446X_SET_PROPERTY_1( 0x0200, x )
#define FRR_CTL_B_MODE( x )                 SI446X_SET_PROPERTY_1( 0x0201, x )
#define FRR_CTL_C_MODE( x )                 SI446X_SET_PROPERTY_1( 0x0202, x )
#define FRR_CTL_D_MODE( x )                 SI446X_SET_PROPERTY_1( 0x0203, x )

extern INT8U config_table[];
#endif

#include "at32f4xx.h"
#include "stdio.h"

#define checksum ((uint32_t)0x08080000)
#define Total_Liter ((uint32_t)0x08080001)
#define First_Block ((uint32_t)0x08080005)
#define total_Block ((uint32_t)0x08080006)
#define Recodes_In_Last_Block ((uint32_t)0x08080007)
#define send_data_flag ((uint32_t)0x08080FF5)

#define Block1 ((uint32_t)0x0808000D)
#define Block2 ((uint32_t)0x08080209)
#define Block3 ((uint32_t)0x08080405)
#define Block4 ((uint32_t)0x08080601)
#define Block5 ((uint32_t)0x080807FD)
#define Block6 ((uint32_t)0x080809F9)
#define Block7 ((uint32_t)0x08080BF5)

#define Block1_time ((uint32_t)0x08080009)
#define Block2_time ((uint32_t)0x08080205)
#define Block3_time ((uint32_t)0x08080401)
#define Block4_time ((uint32_t)0x080805FD)
#define Block5_time ((uint32_t)0x080807F9)
#define Block6_time ((uint32_t)0x080809F5)
#define Block7_time ((uint32_t)0x08080BF1)

#define event_checksum ((uint32_t)0x08080DED)
#define event_total ((uint32_t)0x08080DEE)
#define event_idx_first ((uint32_t)0x08080DEF)
#define event_idx_last ((uint32_t)0x08080DF0)
#define event_index ((uint32_t)0x08080DF1)
#define event_time ((uint32_t)0x08080DF2)
#define event_number ((uint32_t)0x08080DF6)

extern uint8_t eeprom_data[510];
extern uint8_t response_buf[510];
extern uint8_t time_buf[4];

void eeprom_init(void);
void check_block(uint16_t RC_flag,long data,long date);
void block_flag(uint8_t value);
//======================================================write

void eeprom_write(uint32_t address,uint8_t data);
void eeprom_write16(uint32_t address,uint16_t data);
void eeprom_write32(uint32_t address,long data);
void eeprom_save_data(long data,long date);
void eeprom_save_event(long date , uint8_t number);
uint16_t RC_write(uint16_t RC);
uint16_t send_data_flag_write(int RC);

//======================================================Digital Convert

uint32_t longtobyteto32(long value);
uint16_t longtobyteto16(long value);
uint8_t longtobyteto8(long value);

//====================================================read

long eeprom_read_data(long index , long count);
void eeprom_read(uint32_t Address ,long length);
void read_time(long index);
long total_count(int RC);
uint16_t RC_value(void);
uint16_t read_send_data_flag(void);

// frank
#define EEP_C256_SEL  0xA0
#define RTC_T00_SEL   0xD0
#define PCF8576_SEL		0x70
#define EEP_C256_PSIZE  128

void udf_EEP_Init(void);
void udf_EEP_BufferRead(uint8_t dev_sel, uint32_t data_addr, uint8_t *data_buffer, uint32_t data_len);
void udf_EEP_PageWrite(uint8_t dev_sel, uint32_t data_addr, uint8_t *data_buffer, uint32_t data_len);
void udf_EEP_BufferWrite(uint8_t dev_sel, uint32_t data_addr, uint8_t *data_buffer, uint32_t data_len);
void EEP_GPIO_Disable(void);
unsigned char udf_BCD_to_HEX(unsigned char bcdbuf);
unsigned char udf_HEX_to_BCD(unsigned char hexbuf);





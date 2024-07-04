#include <stdio.h>
#include <ctype.h>
#include "crypto.h"
#include "eeprom.h"
#include "uart.h"
#include <string.h>
#include "time.h"
#include "event.h"
#include "rtc.h"
#include "at32f4xx_flash.h"
#include "at32f4xx_iwdg.h"
#include <stdbool.h>
#define FLASH_SIZE	(1024*1024)
#define APP_SIZE		(480*1024)
#define OTA_SIZE		(16*1024)
#define PAGE_SIZE		(2*1024)
#define ADDR_SIZE		4
#define FLASH_APP_ADDR					(u32)(FLASH_BASE+OTA_SIZE)  						// APP Area: 0x08004000~0x0807FFFF
#define FLASH_BKP_ADDR					(u32)(FLASH_BASE+(FLASH_SIZE/2))  			// BKP Area: 0x08080000~0x080FFFFF
#define FLASH_BKP_END_ADDR			(u32)(FLASH_BKP_ADDR+APP_SIZE)
#define APP_UPGRADE_FLAG_ADDR		(u32)(FLASH_APP_ADDR-PAGE_SIZE)
#define APP_UPGRADE_FLAG 				0x41544B38


typedef enum {
    OTA_NOT_STARTED,
    OTA_START,
    OTA_DOWNLOAD,
    OTA_VERIFY,
    OTA_VERIFY_FAIL,
		OTA_CHECK_RT581_IDLE,
		OTA_ERASE,
		OTA_INSTALL,
		OTA_COMPLETE
} _OTASTART;
extern _OTASTART OTASTART;
void FW_MD5Generation(unsigned char *rawDataTXT, uint32_t rawDataLength, uint8_t initialFlag);
extern unsigned char FWMD5generation[CRL_MD5_SIZE], FWblocksStatus[512];
extern uint64_t OTA_STARTTIME,OTA_FCtype_STARTTIME,OTA_CHECK_RT581_IDLE_StartTime,OTA_Erase_StartTime;
extern uint64_t OTA_SENDRT581_FlashCommand_Retry_StartTime;
extern uint64_t OTA_DelayReset;
extern uint32_t OTA_totalPackets; 
extern char OTAPackets[2];
extern uint32_t  current_OTA_package;
extern  uint32_t wFlashAddr;
extern char OTA_MDK[16];
extern int OTA_TASK_ID;
extern uint8_t OTA_RetrySec,OTATIMEOUT;
void OTA_SaveFlash(unsigned char *recvbuf);
#define OTA_RT581_LM 4
#define OTA_LM 3
#define OTA_Broadcast_RM 2
#define OTA_Alone_RM 1
#define OTA_NO_ONE 0
extern uint8_t OTA_Role;
void OTA_function(void);
void Check_OTA_state(int recvbuf);
void OTA_RetryCommand(void);
void OTA_Action(void);
void send_OTARafael_command(char *command_data,u16 command_len);
void OTA_SEND_RT581_Action(void);
extern uint8_t OTADEBUG;
bool EraseFlashPages(uint32_t startAddress, uint32_t numPages, uint32_t pageSize);
bool EraseFlashAndRetry(uint32_t startAddress, uint32_t numPages, uint32_t pageSize, int maxRetries);
extern uint32_t ota_current_packet;
extern uint8_t OTAFAIL;
extern uint8_t OTA_C0COMMAND;
extern int finalOtaPacketLength;
extern uint8_t RT581CRCCHECK;
extern uint8_t RT581_UNRESPOND_COUNT;

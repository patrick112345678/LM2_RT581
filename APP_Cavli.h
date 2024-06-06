
#ifndef APP_CAVLI_H
#define APP_CAVLI_H

#include <stdint.h>
#include "time.h"
#define STATUS_4G_Ready		  2	
#define STATUS_4G_Pending   1
#define STATUS_4G_Inactive  0
#define CHECKCAVLITIME      3 //Min

typedef enum
{
	INITSTATUS,
	SIMSWAP,
	CREG,
	CGDCONT,
	CGPADDR,
	CIPMUX,
	TCPFMT,
	CIPSERVER,
	CIPSTATUS,
	Cavli_Preliminary_Work_Completed
} CavliBootSteps;
extern CavliBootSteps _CavliBootSteps;

typedef struct 
{
	int errorCode;
	const char* errorMessage;
} CmeError;

typedef enum
{
	INIT,
	CIPSTART,
	CIPCLOSE,
	CIPSENDLEN,
	CIPSEND,	
} CavliSend;
extern CavliSend Cavli_Send;

typedef enum
{
	_IDLE,
	_BUSY,
}CavliSendStatus;
extern CavliSendStatus _CavliSendStatus;
typedef enum
{
	_INIT,
	_SUCCESS,
	_FAIL
}CavliSendRespond;
extern CavliSendRespond CavliSend_Respond;
extern uint64_t CAVLISTATUSCHECKSTARTTIME;
extern int ce;
extern uint8_t cavli_wait;
extern uint16_t SOCKET_PORT;
extern uint8_t CavliCommandRetryCount;
extern uint8_t CavliCFUNCount;
extern uint8_t CAVLISENDCOUNT;
extern uint64_t _CavliBootStepsTimeout;
extern uint8_t Cavli_ResetCount;
extern uint8_t AM2_IP[4];		
extern uint8_t CAVLI_BUSY;
extern int busy_idle;
extern int cavli_idle;
extern char cavli_databuff[1500];
extern uint8_t Client_channel;
extern uint8_t CavliReady;
extern uint8_t Hardware4GResetCount;
extern int Channels[8];
extern int ChannelCount;
extern uint8_t CavliSendStatusCount;
extern uint8_t Cavli_SendNOResponseCount;
extern uint8_t CME_ERRORCOUNT;
uint8_t udf_Cavli_Send(unsigned char *data);
void udf_CavliBootSteps_Actions(void);
void udf_CAVLI_CFUN(void);
void udf_Cavli_Arrived_Actions(void);
void CavliPeriodicDetection(void);
void udf_Cavli_atcmd(char *cmd);	
void udf_Cavli_Command(char *recvbuf);
void udf_Cavli_Arrived_Actions(void);
void udf_Cavli_Bootup(void);
void CavliSendActionFunction(void);
void checkIfSendCommandsAreConcatenated(const char* data);
void checkIfHESCommandsAreConcatenated(const char* data); 
void checkCavliBusyFlag(void);
void checkCavliSendStatusFlag(void);
void checkCavliSend_RespondFlag(void);
void checkCavliBootStepsFlag(void);
void checkCavliClientChannelStatus(void);
void extractTcpConnectedChannels(const char *statusString, int *channels, int maxChannels, int *count) ;
void periodicallyCloseClientChannels(void);
void findConcatenatedCommands(const unsigned char* hexData, int length);
//void udf_Cavli_LDO_Reset(void);
#endif

#include <stdio.h>
#include "crypto.h"
#include "main.h"
#include "eeprom.h"
#include "uart.h"
#include <string.h>
#include "time.h"
#include "loadprofile.h"
#include "event.h"
#include "rtc.h"
#include "APP_Cavli.h"
#include <ctype.h>
#include "time.h"

CavliSend Cavli_Send = INIT;
CavliSendStatus _CavliSendStatus = _IDLE;
CavliSendRespond CavliSend_Respond = _INIT;
CavliBootSteps _CavliBootSteps  = INITSTATUS;

uint8_t cavli_wait = 0;
uint16_t SOCKET_PORT = 0;
uint8_t CavliCommandRetryCount = 0;
uint8_t CavliCFUNCount = 0;
uint64_t _CavliBootStepsTimeout = 0;
uint8_t Cavli_ResetCount = 0;
uint8_t AM2_IP[4];		
int ce;
int busy_idle = 0;
int cavli_idle = 0;
uint8_t CAVLI_BUSY;
char cavli_databuff[1500];
uint8_t Client_channel = 0;
uint8_t CavliReady = 0;
uint8_t Hardware4GResetCount = 0;
uint64_t CAVLISTATUSCHECKSTARTTIME;
int Channels[8];
int ChannelCount;
uint8_t CAVLISENDCOUNT = 0;
uint8_t CavliSendStatusCount = 0;
uint8_t Cavli_SendNOResponseCount = 0;
uint8_t CME_ERRORCOUNT = 0;
const char* getErrorMessage(int code, CmeError *cmeErrors, int cmeErrorCount) 
{
	for (ce = 0; ce < cmeErrorCount; ++ce) 
	{
			if (cmeErrors[ce].errorCode == code) 
			{
					return cmeErrors[ce].errorMessage;
			}
	}
	return "Unknown error"; 
}
void findConcatenatedCommands(const unsigned char* hexData, int length)
{
	char asciiData[1500];
	int asciiLength = 0,i;
	const char* closeOk = "CLOSE OK";
	const char* sendOk = "SEND OK";
	const char* connectOk = "CONNECT OK";
	const char* clientOk = "CLIENT NOT EXIST";
	const char* CLOSED  = "CLOSED";
	for (i = 0; i < length; i++) {
			if (hexData[i] >= 32 && hexData[i] <= 126) 
			{
					asciiData[asciiLength++] = hexData[i];
			}
	}
	asciiData[asciiLength] = '\0';  

	printf("Processed ASCII Data: %s\n", asciiData);

  if (strstr(asciiData, closeOk) != NULL) 
	{
			log_info("Close Hes channel ok");
			sendels61busyflagstart = (u32)now_time + RTC_CNT;
			sendels61busyflag = 0;
			Cavli_Send = INIT;
			CavliSend_Respond = _SUCCESS;
			CAVLI_BUSY = 0;
			Cavli_SendNOResponseCount = 0;
	}
	if (strstr(asciiData, sendOk) != NULL) 
	{
	 if(Cavli_Send == CIPSEND)
	 {
		 log_info("Sent to Hes Ok");
		 if(sendIndex > 0)
			{	
//					log_info("SendIndex > 0 Channel NO CLOSE");			
				Cavli_Send = CIPSENDLEN;
				CavliSend_Respond = _SUCCESS;
				sendels61busyflagstart = (u32)now_time + RTC_CNT;
				sendels61busyflag = 0;
				CAVLI_BUSY = 0;			
			}
			else 
				Cavli_Send = CIPCLOSE;
			Cavli_SendNOResponseCount = 0;
		}
		else
			log_info("Cavli_Send = %d",Cavli_Send);
	}
	if (strstr(asciiData, connectOk) != NULL) 
	{
	 if(Cavli_Send == CIPSTART)
	 {
			log_info("Open Hes channel ok");
				Cavli_Send = CIPSENDLEN;
	 }
	}
	if (strstr(asciiData, clientOk) != NULL) 
	{		
		if(Cavli_Send == CIPCLOSE)
		{
			sendels61busyflagstart = (u32)now_time + RTC_CNT;
			sendels61busyflag = 0;
			CAVLI_BUSY = 0;
			Cavli_Send = INIT;
			CavliSend_Respond = _SUCCESS;
			Cavli_SendNOResponseCount = 0;
		}
	}
	if (strstr(asciiData, CLOSED) != NULL) 
	{
		log_info("Close the channel after the HES command has been sent.");
		Socket_CONNECT = 0;
	}
}



void checkIfSendCommandsAreConcatenated(const char* data)
{
	const char* closeOk = "CLOSE OK";
	const char* sendOk = "SEND OK";
	const char* connectOk = "CONNECT OK";
	const char* clientOk = "CLIENT NOT EXIST";

	
	if (strstr(data, closeOk) != NULL) 
	{
		if(Cavli_Send == CIPSEND)
		{
			log_info("Close Hes channel ok");
			sendels61busyflagstart = (u32)now_time + RTC_CNT;
			sendels61busyflag = 0;
			Cavli_Send = INIT;
			CavliSend_Respond = _SUCCESS;
			CAVLI_BUSY = 0;
			Cavli_SendNOResponseCount = 0;
		}
	}
	if (strstr(data, sendOk) != NULL) 
	{
	 if(Cavli_Send == CIPSEND)
	 {
		 log_info("Sent to Hes Ok");
		 if(sendIndex > 0)
			{	
//					log_info("SendIndex > 0 Channel NO CLOSE");			
				Cavli_Send = CIPSENDLEN;
				CavliSend_Respond = _SUCCESS;
				sendels61busyflagstart = (u32)now_time + RTC_CNT;
				sendels61busyflag = 0;
				CAVLI_BUSY = 0;			
			}
			else 
				Cavli_Send = CIPCLOSE;
			Cavli_SendNOResponseCount = 0;
		}
		else
			log_info("Cavli_Send = %d",Cavli_Send);
	}
	if (strstr(data, connectOk) != NULL) 
	{
	 if(Cavli_Send == CIPSTART)
	 {
			log_info("Open Hes channel ok");
				Cavli_Send = CIPSENDLEN;
	 }
	}
	if (strstr(data, clientOk) != NULL) 
	{		
		if(Cavli_Send == CIPCLOSE)
		{
			sendels61busyflagstart = (u32)now_time + RTC_CNT;
			sendels61busyflag = 0;
			CAVLI_BUSY = 0;
			Cavli_Send = INIT;
			CavliSend_Respond = _SUCCESS;
			Cavli_SendNOResponseCount = 0;
		}
	}
	
}
void CavliSendActionFunction(void)
{
	if(_CavliSendStatus == _IDLE && _CavliBootSteps == Cavli_Preliminary_Work_Completed)
  {
		if(Cavli_Send != INIT)
		{
			udf_Cavli_Arrived_Actions();
		}
  }
	if(sendels61busyflag == 1 && Cavli_Send == INIT && CAVLI_BUSY == 1)
	{
		Cavli_Send = CIPSTART;
	}
	if(_CavliSendStatus == _BUSY)
	{
		if (CavliSendStatusCount < 255) 
		{
			CavliSendStatusCount++;
		}

		if(CavliSendStatusCount > 20)
		{
			log_info("The '_CavliSendStatus' flag is in an abnormal state");
			_CavliSendStatus = _IDLE;
			CavliSendStatusCount = 0;
		}			
	}
	
}
void CavliPeriodicDetection(void)
{		
		checkCavliBusyFlag();
    checkCavliSend_RespondFlag();
    checkCavliBootStepsFlag();
		checkCavliSendStatusFlag();
    CavliSendActionFunction();  
		checkCavliClientChannelStatus();
		periodicallyCloseClientChannels();
	  
}
void udf_Cavli_atcmd(char *cmd)
{
	int len, i;
	char cmd_c;
	
	len = strlen(cmd);
	
	for (i=0; i<len; i++)
	{
		cmd_c=cmd[i];

		USART_SendData(USART3, cmd_c);
		while(!(USART3->STS & USART_FLAG_TXE));
	}
	_CavliSendStatus = _BUSY;
	//CavliSend_Respond = _INIT; // init result
}

void Cavli_Command_Retry(void)
{
	uint8_t i = 0;
	char _CavliBootSteps_st[200];
	char apn_st[80];
	printf("Command Retry\r\n");
	if(++CavliCommandRetryCount < 3)
	{
			switch(_CavliBootSteps)
			{
				case SIMSWAP:
				printf("1. ");
				printf("AT^SIMSWAP?\r\n");
				udf_Cavli_atcmd("\r\nAT^SIMSWAP?\r\n");
				break;
				
				case CREG:
					printf("2. ");
					printf("AT+CEREG?\r\n");
					udf_Cavli_atcmd("\r\nAT+CEREG?\r\n");
				break;
				
				case CGDCONT:
					printf("3. ");			
					for(i=0 ;i<Configuration_Page[33] ;i++)
						apn_st[i] = Configuration_Page[i+34];
					apn_st[Configuration_Page[33]] = '\0';
					sprintf(_CavliBootSteps_st, "AT+CGDCONT=1,\"IP\",\"%s\"\r\n",apn_st);
					printf("AT+CGDCONT=1,\"IP\",\"%s\"\r\n",apn_st);
					udf_Cavli_atcmd(_CavliBootSteps_st);
				break;
				
				case CGPADDR:
					printf("4. ");
					printf("AT+CGPADDR\r\n");
					udf_Cavli_atcmd("AT+CGPADDR\r\n");
				break;
				
				case CIPMUX:
					printf("5. ");
					printf("AT+CIPMUX=1\r\n");
					udf_Cavli_atcmd("AT+CIPMUX=1\r\n");
				break;
				
				
				case TCPFMT:
					printf("6. ");
					printf("AT+TCPFMT=2\r\n");
					udf_Cavli_atcmd("AT+TCPFMT=2\r\n");
				break;
				
				case CIPSERVER:
					printf("7. ");
					sprintf(_CavliBootSteps_st, "AT+CIPSERVER=1,%d\r\n",SOCKET_PORT);
					printf("AT+CIPSERVER=1,%d\r\n",SOCKET_PORT);				
					udf_Cavli_atcmd(_CavliBootSteps_st);
				break;
				
				case CIPSTATUS:
					printf("8. ");
					printf("AT+CIPSTATUS\r\n");
					udf_Cavli_atcmd("AT+CIPSTATUS\r\n");
				break;
				
				
				
				case Cavli_Preliminary_Work_Completed:
					printf("Cavli Preliminary Work Completed\r\n");
				break;
				default:
					CavliCFUNCount = 0;
				break;
		}
	}
	else
	{
		printf("The Cavli command has been retried 3 times unsuccessfully. Restart the Cavli module.\n");
		CavliCommandRetryCount = 0;
		if(CavliCFUNCount < 3)
		{
			udf_CAVLI_CFUN();
			CavliCFUNCount++;
			_CavliBootSteps = INITSTATUS;
		}
		else
		{
			printf("Hardware4G Reset\r\n");
			Hardware4GResetCount++;         
//      udf_Cavli_LDO_Reset();
//			Delay2(2000);
			udf_Cavli_Bootup();
			if(Hardware4GResetCount > 2)
			{
					printf("Hardware4GResetCount > 2 Reset\r\n");
					NVIC_SystemReset();
			}
		}
		
	}
}

void CERG_Command_respond(uint8_t value)
{
	switch(value)
	{
		case 0:
			printf("Not registered, MT is not currently searching a new operator \r\n");
			CavliCommandRetryCount = 0;
			if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
				_CavliBootSteps = CGDCONT;
			break;
		case 1:
			printf("Registered, home network (not applicable) \r\n");
			CavliCommandRetryCount = 0;
			if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
				_CavliBootSteps = CGDCONT;
			break;
		case 2:
			printf("Not registered, but MT is currently searching a new operator to register to\r\n");
		break;
		case 3:
			printf("Registrations denied \r\n");
		break;
		case 4:
			printf("Unknowns (e.g., out of GERAN/UTRAN/E-UTRAN coverage)\r\n");
		break;
		case 5:
			printf("Registered, roaming (not applicable) \r\n");
		break;
		case 6:
			printf("Registered for SMS only, home network (applicable only when <AcT> indicates E-UTRAN) \r\n");
			CavliCommandRetryCount = 0;
			if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
				_CavliBootSteps = CGDCONT;
		break;
		case 7:
			printf("Registered for SMS only, roaming (applicable only when <AcT> indicates E-UTRAN) \r\n");
		break;
		case 8:
			printf("Attached for emergency bearer services only (not applicable) \r\n");
		break;
		case 9:
			printf(" Registered for CSFB not preferred, home network (not applicable) \r\n");
		break;
		case 10:
			printf("Registered for CSFB not preferred, roaming (not applicable)\r\n");
		break;
		
	}
//	if(value != 1)
//	{
//		Cavli_Command_Retry();
//	}
}
void CME_Error_Function(char *recvbuf)
{
	const char* errorMessage;
	int value = 0,cmeErrorCount;
	CmeError cmeErrors[] = 
	{
			{0, "Phone failure"},
			{1, "No connection to phone"},
			{2, "Phone adapter link reserved"},
			{3, "Operation not allowed"},
			{4, "Operation not supported"},
			{5, "PH_SIM PIN required"},
			{6, "PH_FSIM PIN required"},
			{7, "PH_FSIM PUK required"},
			{10, "SIM not inserted"},
			{11, "SIM PIN required"},
			{12, "SIM PUK required"},
			{13, "SIM failure"},
			{14, "SIM busy"},
			{15, "SIM wrong"},
			{16, "Incorrect password"},
			{17, "SIM PIN2 required"},
			{18, "SIM PUK2 required"},
			{20, "Memory full"},
			{21, "Invalid index"},
			{22, "Not found"},
			{23, "Memory failure"},
			{24, "Text string too long"},
			{25, "Invalid characters in text string"},
			{26, "Dial string too long"},
			{27, "Invalid characters in dial string"},
			{30, "No network service"},
			{31, "Network timeout"},
			{32, "Network not allowed, emergency calls only"},
			{40, "Network personalization PIN required"},
			{41, "Network personalization PUK required"},
			{42, "Network subset personalization PIN required"},
			{43, "Network subset personalization PUK required"},
			{44, "Service provider personalization PIN required"},
			{45, "Service provider personalization PUK required"},
			{46, "Corporate personalization PIN required"},
			{47, "Corporate personalization PUK required"},
			{48, "PH-SIM PUK required"},
			{50, "Occurs when the input command is wrong"},
			{100, "Check the SIM card has valid active data connection"},
			{103, "Illegal MS"},
			{106, "Illegal ME"},
			{107, "GPRS services not allowed"},
			{111, "PLMN not allowed"},
			{112, "Location area not allowed"},
			{113, "Roaming not allowed in this location area"},
			{126, "Operation temporary not allowed"},
			{132, "Service operation not supported"},
			{133, "Requested service option not subscribed"},
			{134, "Service option temporary out of order"},
	};
	char* found_ptr = strstr(recvbuf, "+CME ERROR: ");
	char* num_start_ptr = found_ptr + strlen("+CME ERROR: ");
	
	char* end_ptr;
	value = (int)strtol(num_start_ptr, &end_ptr, 10);
	 cmeErrorCount = sizeof(cmeErrors) / sizeof(CmeError);

	// Function to get error message by code

	errorMessage = getErrorMessage(value, cmeErrors, cmeErrorCount);
  printf("Error %d: %s\n", value, errorMessage);  
	if((int)errorMessage == 100)
	{
		Cavli_SendNOResponseCount = 0;
		CME_ERRORCOUNT++;
		if(CME_ERRORCOUNT > 20)
		{
			log_info("Cavli ERROR Count > 20");
			Cavli_Send = INIT;
			udf_CAVLI_CFUN();
		}
	}
		
}
void udf_Cavli_Command(char *recvbuf)
{
	 
	int value = 0;
	char *csqP;
	char buffer[1];
	int8_t Cavli_CSQ = 0;

//	sprintf(strbuf,"Original string: '%s'\n", recvbuf);
//	printf(strbuf);
	if (strstr((const char *)recvbuf, "+ATREADY") != NULL)
	{
		printf("Cavli init start!\r\n");
		_CavliBootSteps = SIMSWAP;
		cavli_wait = 3;
		Hardware4GResetCount = 0;
    CavliCommandRetryCount = 0;
		_CavliBootStepsTimeout = 0;
		Cavli_ResetCount = 0;
		CavliReady = STATUS_4G_Inactive;
		_CavliSendStatus = _IDLE;
		CavliSendStatusCount = 0;
		CavliSend_Respond = _INIT;
		CavliCFUNCount = 0;
		busy_idle = 0;
		_CavliBootStepsTimeout = 0;
	}
	else if(_CavliBootSteps == CGPADDR)
	{
		char* ipStart;
		char* ipEnd;
		char IPv4[16] = {0}; 


		if (strstr((const char *)recvbuf, "+CGPADDR: ") != NULL) 
		{
				ipStart = strstr((const char *)recvbuf, "+CGPADDR: ");
				if (ipStart != NULL) 
				{
						ipStart += strlen("+CGPADDR: 1,"); 
						ipEnd = strchr(ipStart, '\n'); 
						if (ipEnd != NULL && (ipEnd - ipStart < sizeof(IPv4))) 
						{
								strncpy(IPv4, ipStart, ipEnd - ipStart); 
								IPv4[ipEnd - ipStart] = '\0'; 
								if (sscanf(IPv4, "%d.%d.%d.%d",  (int *)&AM2_IP[0],  (int *)&AM2_IP[1],  (int *)&AM2_IP[2],  (int *)&AM2_IP[3]) == 4)
								{   
										printf("IP address parts: %d.%d.%d.%d\n", AM2_IP[0], AM2_IP[1], AM2_IP[2], AM2_IP[3]);
										CavliCommandRetryCount = 0;
										if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
												_CavliBootSteps = CIPMUX;                                
								} 
								else 
								{
										printf("Failed to parse IP address.\n");
								}
														
						} 
						else 
						{           
								printf("No IP address found in the expected format.\n");
								Cavli_Command_Retry();
						}
				} 
				else 
				{
						printf("No IP address found.\n");
						Cavli_Command_Retry();
				}
				checkIfHESCommandsAreConcatenated((const char *)recvbuf);
		}

		else 
		{			 
			printf("The message does not contain the expected '+CGPADDR: ' prefix.\n");
		}
	}
	else if((strstr((const char *)recvbuf, ",CLOSED")) != NULL)
	{
			log_info("Close the channel after the HES command has been sent.");
			Socket_CONNECT = 0;
			if(Cavli_Send != INIT)
				checkIfSendCommandsAreConcatenated((const char *)recvbuf);
	}
	else if((strstr((const char *)recvbuf, "REMOTE IP: ")) != NULL)
	{	
		Socket_CONNECT = 1;
		Socket_CONNECT_StartTime = (u32)now_time + RTC_CNT;
		printf("Service Send Command.\r\n");
		Client_channel = 6;
	
		if (isdigit(recvbuf[2])) 
		{
        Client_channel = recvbuf[2] - '0';
				printf("Client channel is set to: %d\n", Client_channel);
    }
		else
		{
			printf("Client_channel not number\r\n");
		}
		if(Cavli_Send != INIT)
			checkIfSendCommandsAreConcatenated((const char *)recvbuf);
	}
	else if((strstr((const char *)recvbuf, "+CIPSTART:")) != NULL)
	{
		if((strstr((const char *)recvbuf, "CONNECT OK")) != NULL)
		{
			Cavli_Send = CIPSENDLEN;
			CME_ERRORCOUNT = 0;
		}
		else if((strstr((const char *)recvbuf, "CONNECT FAIL")) != NULL)
		{
			Cavli_Send = CIPSTART;
			CavliSend_Respond = _FAIL;
			Cavli_SendNOResponseCount = 0;
		}
		if(strstr((const char *)recvbuf, "+CME ERROR:") != NULL)									
		{
			CME_Error_Function((char *)recvbuf);
		}
		checkIfHESCommandsAreConcatenated((const char *)recvbuf);
	}
	else if((strstr((const char *)recvbuf, "+CIPSEND:")) != NULL)
	{
		if((strstr((const char *)recvbuf, "SEND OK")) != NULL)
		{
			if(sendIndex > 0)
			{	
//				log_info("SendIndex > 0 Channel NO CLOSE");
				Cavli_Send = CIPSENDLEN;
				CavliSend_Respond = _SUCCESS;
				sendels61busyflagstart = 0;
				sendels61busyflag = 0;
				CAVLI_BUSY = 0;
				Cavli_SendNOResponseCount = 0;
			}
			else 
				Cavli_Send = CIPCLOSE;
		}
		else if((strstr((const char *)recvbuf, "SEND FAIL")) != NULL)
		{
			Cavli_Send = CIPSEND;
			Cavli_SendNOResponseCount = 0;
			CavliSend_Respond = _FAIL;
		}
		if(strstr((const char *)recvbuf, "+CME ERROR:") != NULL)
		{
			CME_Error_Function((char *)recvbuf);
		}
		checkIfHESCommandsAreConcatenated((const char *)recvbuf);
	}
	else if((strstr((const char *)recvbuf, "CLOSE")) != NULL)
	{
		if((strstr((const char *)recvbuf, "CLOSE OK")) != NULL)
		{
			if(Cavli_Send == CIPSEND)
			{
				sendels61busyflagstart = (u32)now_time + RTC_CNT;
				sendels61busyflag = 0;
				CAVLI_BUSY = 0;
				Cavli_Send = INIT;
				CavliSend_Respond = _SUCCESS;
				Cavli_SendNOResponseCount = 0;
			}
		}
		else if((strstr((const char *)recvbuf, "CLOSE FAIL")) != NULL)
		{
			Cavli_Send = CIPCLOSE;
			CavliSend_Respond = _FAIL;
			Cavli_SendNOResponseCount = 0;
		}

		if(strstr((const char *)recvbuf, "+CME ERROR:") != NULL)
		{
			CME_Error_Function((char *)recvbuf);
		}
		checkIfHESCommandsAreConcatenated((const char *)recvbuf);
	}
	
	else if (strstr((const char *)recvbuf, "^SIMSWAP: 1") != NULL)
	{
		CavliCommandRetryCount = 0;
		if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
			_CavliBootSteps = CREG;
	}
	else if (strstr((const char *)recvbuf, "^SIMSWAP: 0") != NULL)
	{
		printf("Sending AT^SIMSWAP=1 command.\n");
		udf_Cavli_atcmd("AT^SIMSWAP=1\r\n");
	} 
	else if (strstr((const char *)recvbuf, "+CEREG: 0,") != NULL)
	{
		char* found_ptr = strstr(recvbuf, "+CEREG: 0,");
		char* num_start_ptr = found_ptr + strlen("+CEREG: 0,");

    
    char* end_ptr;
    value = (int)strtol(num_start_ptr, &end_ptr, 10);

    if (num_start_ptr != end_ptr) 
    {

        if (value >= 0 && value <= 10) 
        {
						printf("Parsed value: %d\n", value);
            CERG_Command_respond(value);
        }
        else
        {
            printf("Value out of expected range.\n");
						Cavli_Command_Retry();
        }
    }
    else
    {
        printf("Failed to parse value.\n");
				Cavli_Command_Retry();
    }
	}
	else if (strstr((const char *)recvbuf, "SERVER OK") != NULL)
	{
		CavliCommandRetryCount = 0;
		if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
			_CavliBootSteps = CIPSTATUS;
	}
	else if (strstr((const char *)recvbuf, "S:0") != NULL)
	{
			char expectedString[100]; 
			CAVLISTATUSCHECKSTARTTIME = (uint64_t) now_time + RTC_CNT;
			sprintf(expectedString, "S:0,TCP,%d.%d.%d.%d,0.0.0.0,%d,LISTENING", 
							AM2_IP[0], AM2_IP[1], AM2_IP[2], AM2_IP[3], SOCKET_PORT);

			if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
			{
					if (strstr(recvbuf, expectedString) != NULL)
					{		 
							_CavliBootSteps = Cavli_Preliminary_Work_Completed;
							printf("Cavli Step Finish: %d / %d\n",_CavliBootSteps,Cavli_Preliminary_Work_Completed);
							printf("The socket server has been successfully established.\n");
							CavliReady = STATUS_4G_Ready;
							CavliCommandRetryCount = 0;
							CavliCFUNCount = 0;
							CAVLI_BUSY = 0;
					} 
					else 
					{
							printf("The socket server has been established incorrectly.\n");
							Cavli_Command_Retry();
					}
			}
			if(_CavliBootSteps == Cavli_Preliminary_Work_Completed)
					extractTcpConnectedChannels((const char *)recvbuf, Channels, 8, &ChannelCount);
	}
	else if (strstr((const char *)recvbuf, "C:0") != NULL)
	{
			CAVLISTATUSCHECKSTARTTIME = (uint64_t) now_time + RTC_CNT;
			if (strstr((const char *)recvbuf, "C:1") != NULL) 
			if (strstr((const char *)recvbuf, "C:2") != NULL) 
			if (strstr((const char *)recvbuf, "C:3") != NULL) 
			if (strstr((const char *)recvbuf, "C:4") != NULL) 
			if (strstr((const char *)recvbuf, "C:5") != NULL) 
			if (strstr((const char *)recvbuf, "C:6") != NULL) 
			if (strstr((const char *)recvbuf, "C:7") != NULL) 
			{
					
        if (strstr((const char *)recvbuf, "S:0") != NULL) 
				{
						;
        }
				else 
				{
					if(_CavliBootSteps == Cavli_Preliminary_Work_Completed)
					{
						log_info("Server closed unexpectedly, entering CFUN mode.");
						udf_CAVLI_CFUN();
					}
        }
    }

			
	}

	else if(strstr((const char *)recvbuf, "CLIENT NOT EXIST") != NULL)
	{																			 
		sendels61busyflagstart = (u32)now_time + RTC_CNT;
		sendels61busyflag = 0;
		CAVLI_BUSY = 0;
		Cavli_Send = INIT;
		CavliSend_Respond = _SUCCESS;
		Cavli_SendNOResponseCount = 0;
	}
	else if(strstr((const char *)recvbuf, "OK") != NULL)
	{		
		if(_CavliBootSteps == CGDCONT)
		{
			CavliCommandRetryCount = 0;
			if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
				_CavliBootSteps = CGPADDR;
		}
		else if(_CavliBootSteps == CIPMUX)
		{
			CavliCommandRetryCount = 0;
			if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
				_CavliBootSteps = TCPFMT;
		}
		else if(_CavliBootSteps == TCPFMT)
		{
			CavliCommandRetryCount = 0;
			_CavliBootSteps = CIPSERVER;
		}
	}
	else if(strstr((const char *)recvbuf, "+CME ERROR:") != NULL)
	{
		CME_Error_Function((char *)recvbuf);
		Cavli_Command_Retry();
	}
	else if(strstr((const char *)recvbuf, "ERROR") != NULL)
	{
//		if(Cavli_Send == INIT)
		if(_CavliBootSteps != Cavli_Preliminary_Work_Completed)
			Cavli_Command_Retry();
		else if(Cavli_Send != INIT)
		{
			if(CAVLISENDCOUNT <= 3)
			{
				CAVLISENDCOUNT++; 
				udf_Cavli_Arrived_Actions();
			}
			else
			{
				CAVLISENDCOUNT = 0;
				Cavli_Send = CIPSTART;
				CavliCFUNCount++;
				if(CavliCFUNCount >= 3)
					udf_CAVLI_CFUN();
				
			}
		}
	}
	if(strstr((const char *)recvbuf, "+CSQ: ") != NULL)
	{
		csqP = strstr((const char *)recvbuf, "+CSQ: ");
		Cavli_CSQ = atoi(csqP+5);
		log_info("CSQ = %02x ",Cavli_CSQ);
		
		if(Flag_CSQ == 1)
		{
			buffer[0] = Cavli_CSQ;
			udf_Rafael_data(TASK_ID,0x17,buffer,3,1);
//			Network_Traffic();
			Flag_CSQ = 0;
		}
	}
	
}

void udf_Cavli_Arrived_Actions(void)
{
	int i;
	char strbuf[128];

	_CavliSendStatus = _BUSY;
	
	switch(Cavli_Send)
	{
		case INIT:
		break;
		case CIPSTART:
#if LineDas 
			sprintf(strbuf,"\r\nAT+CIPSTART=\"TCP\",\"218.211.170.209\",%d\r\n",2003);
			//sprintf(strbuf,"\r\nAT+CIPSTART=\"TCP\",\"111.70.39.117\",2003\r\n",SOCKET_PORT);
			printf("\r\nAT+CIPSTART=\"TCP\",\"218.211.170.209\",%d\r\n",2003);
#elif LineDas == 0	  
		  sprintf(strbuf,"\r\nAT+CIPSTART=\"TCP\",\"%s.com\",2003\r\n", &Configuration_Page[27]);
			printf("\r\nAT+CIPSTART=\"TCP\",\"%s.com\",2003\r\n", &Configuration_Page[27]);
#endif		
			Cavli_SendNOResponseCount ++;
			if(CavliSend_Respond == _FAIL)
			{
				
			}
			else if(Cavli_SendNOResponseCount > 3)
			{
				log_info("The 'Cavli_Send' == CIPSTART no Response");
				Cavli_SendNOResponseCount = 0;
				Cavli_Send = INIT;
				udf_CAVLI_CFUN();
			}
			udf_Cavli_atcmd(strbuf);
		break;
		case CIPCLOSE:
			printf("\r\nAT+CIPCLOSE=0\r\n");		
			udf_Cavli_atcmd("\r\nAT+CIPCLOSE=0\r\n");	
			Cavli_SendNOResponseCount ++;
			if(Cavli_SendNOResponseCount > 9)
			{
				log_info("The 'Cavli_Send' == CIPCLOSE no Response");
				Cavli_SendNOResponseCount = 0;
				Cavli_Send = INIT;
			}
		break;
		case CIPSENDLEN:
			sprintf(strbuf,"\r\nAT+CIPSEND=0,%d\r\n",CAVLI_Data_Len);
			printf("\r\nAT+CIPSEND=0,%d\r\n",CAVLI_Data_Len);
			udf_Cavli_atcmd(strbuf);
			_CavliSendStatus = _IDLE;
		  CavliSendStatusCount = 0;
			Cavli_Send = CIPSEND;
		break;
		case CIPSEND:
			log_info("CIPSEND:");
			for (i=0; i<CAVLI_Data_Len; i++)
			{
				printf("%02X ", cavli_databuff[i]);
			}
			printf("\n\r");

			for (i=0; i<CAVLI_Data_Len; i++)
			{
				USART_SendData(USART3, cavli_databuff[i]);
				while(!(USART3->STS & USART_FLAG_TXE));
			}
			Cavli_SendNOResponseCount ++;
			if(Cavli_SendNOResponseCount > 9)
			{
				log_info("The 'Cavli_Send' == CIPSEND no Response");
				Cavli_SendNOResponseCount = 0;
				Cavli_Send = INIT;
			}
		break;
	
		default:
		break;
	}
}
void udf_Cavli_Bootup(void)
{
		// LDO reset 4G
	GPIO_ResetBits(GPIOB, GPIO_Pins_7);
	Delay2(5000);
	GPIO_SetBits(GPIOB, GPIO_Pins_7);
	Delay2(100);
	Delay2(1000);

	GPIO_ResetBits(GPIOA, GPIO_Pins_4);
	Delay2(500);
	GPIO_SetBits(GPIOA, GPIO_Pins_4);	
	Delay2(500);
	GPIO_ResetBits(GPIOA, GPIO_Pins_4);

	Delay2(500);
	
	
	_CavliBootSteps = INITSTATUS;
	Cavli_Send = INIT;
	_CavliSendStatus = _IDLE;
	CavliSendStatusCount = 0;
	CAVLI_BUSY=1; 
}

void udf_CAVLI_CFUN(void)
{
	printf("Cavli CFUN\r\n");
	
	udf_Cavli_atcmd("\r\nAT+CFUN=1,1\r\n");
	

	_CavliBootSteps = INITSTATUS;
	_CavliSendStatus = _IDLE;
	CavliSendStatusCount = 0;
	CavliReady = STATUS_4G_Inactive ;

	
	led_sst=0;
	
	CAVLI_BUSY=1; // frank,201811
}

void udf_CavliBootSteps_Actions(void)
{
	u8 i = 0;
	char _CavliBootSteps_st[200];
	char apn_st[80];
	printf("Cavli Step Finish: %d / %d\r\n",_CavliBootSteps,Cavli_Preliminary_Work_Completed);
	switch(_CavliBootSteps)
	{
		case SIMSWAP:
			printf("1. ");
			printf("AT^SIMSWAP?\r\n");
			udf_Cavli_atcmd("\r\nAT^SIMSWAP?\r\n");			
		break;
		
		case CREG:
			printf("2. ");
			printf("AT+CEREG?\r\n");
			udf_Cavli_atcmd("\r\nAT+CEREG?\r\n");
		break;
		
		case CGDCONT:
			printf("3. ");			
			for(i=0 ;i<Configuration_Page[33] ;i++)
				apn_st[i] = Configuration_Page[i+34];
			apn_st[Configuration_Page[33]] = '\0';
			sprintf(_CavliBootSteps_st, "AT+CGDCONT=1,\"IP\",\"%s\"\r\n",apn_st);
			printf( "AT+CGDCONT=1,\"IP\",\"%s\"\r\n",apn_st);
			udf_Cavli_atcmd(_CavliBootSteps_st);
		break;
		
		case CGPADDR:
			printf("4. ");
			printf("AT+CGPADDR\r\n");
			udf_Cavli_atcmd("AT+CGPADDR\r\n");
		break;
		
		case CIPMUX:
			printf("5. ");
			printf("AT+CIPMUX=1\r\n");
			udf_Cavli_atcmd("AT+CIPMUX=1\r\n");
		break;
		
		
		case TCPFMT:
				printf("6. ");
				printf("AT+TCPFMT=2\r\n");
				udf_Cavli_atcmd("AT+TCPFMT=2\r\n");
		break;
		
		case CIPSERVER:
			printf("7. ");
			sprintf(_CavliBootSteps_st, "AT+CIPSERVER=1,%d\r\n",SOCKET_PORT);
			printf("AT+CIPSERVER=1,%d\r\n",SOCKET_PORT);				
			udf_Cavli_atcmd(_CavliBootSteps_st);
		break;
		
		case CIPSTATUS:
			printf("8. ");
			printf("AT+CIPSTATUS\r\n");
			udf_Cavli_atcmd("AT+CIPSTATUS\r\n");
		break;
		
		default:
			
		break;
	}
}
uint8_t udf_Cavli_Send(unsigned char *data)
{
	
	u16 i=0;
	if(flag_Power_Off == 0)
	{
			CAVLI_Data_Len = data[1]*256+data[2]+4;
	}
	
	else
	{
		CAVLI_Data_Len = data[1]*256+data[2]+4;
	}
	for(i=0; i<CAVLI_Data_Len ;i++)
	{
		cavli_databuff[i]= *(data+i);
	}
	
	if(sendIndex == 0)
	{
			Cavli_Send = CIPSTART;
	}
	else
	{
		if(Cavli_Send == INIT)
			Cavli_Send = CIPSTART;
		else
			Cavli_Send = CIPSENDLEN;
	}
	CAVLI_BUSY = 1;
	uart_len3=0;
  uart_wait_cnt3=0;
	uart_done_flag3=0; // continue other action
	
	return 1;		
}
void checkIfHESCommandsAreConcatenated(const char* data)
{
	const char* REMOTEIP = "REMOTE IP:";
	const char* CLOSED  = "CLOSED";
	if (strstr(data, REMOTEIP) != NULL) 
	{
		Socket_CONNECT = 1;
		Socket_CONNECT_StartTime = (u32)now_time + RTC_CNT;
		printf("Service Send Command.\r\n");
		Client_channel = 6;
	
		if (isdigit(data[2])) 
		{
        Client_channel = data[2] - '0';
				printf("Client channel is set to: %d\n", Client_channel);
    }
		else
		{
			printf("Client_channel not number\r\n");
		}
	}
	if (strstr(data, CLOSED) != NULL) 
	{
		log_info("Close the channel after the HES command has been sent.");
		Socket_CONNECT = 0;
	}
}
void checkCavliBusyFlag(void) 
{
	if(CAVLI_BUSY)
	{

			busy_idle++;
			if(busy_idle > 60000)
				busy_idle = 0;
			if (busy_idle > 150 && sendIndex >= 1)
			{
					busy_idle=0;
					CavliCommandRetryCount++;
					CAVLI_Abnormal_State_Starttime = (uint64_t)now_time + RTC_CNT;
					if(CavliCommandRetryCount >= 2)
					{
							
							CavliCommandRetryCount = 0;
							Hardware4GResetCount++;
							udf_Cavli_Bootup();
							if(Hardware4GResetCount > 2)
							{
									printf("Hardware4GResetCount > 2 Reset\n\r");
									NVIC_SystemReset();
									
							}
					}
					else
					{
						udf_CAVLI_CFUN();
					}
			}
			else if(busy_idle > 100 && sendIndex == 0)
			{
				busy_idle=0;
				CavliCommandRetryCount++;
				CAVLI_Abnormal_State_Starttime = (uint64_t)now_time + RTC_CNT;
				if(CavliCommandRetryCount >= 2)
				{
						
						CavliCommandRetryCount = 0;
						Hardware4GResetCount++;
						udf_Cavli_Bootup();
						if(Hardware4GResetCount > 2)
						{
								printf("Hardware4GResetCount > 2 Reset\n\r");
								NVIC_SystemReset();
								
						}
				}
				else
				{
					udf_CAVLI_CFUN();
				}
			}
	}
	else
	{
			busy_idle = 0;
	}
}
void checkCavliSendStatusFlag(void) 
{
	if (Cavli_Send > CIPCLOSE && CavliSend_Respond == _INIT && _CavliSendStatus != _IDLE)
	{
			cavli_idle++;
			
			if (cavli_idle >10)
			{
					cavli_idle=0;
					_CavliSendStatus = _IDLE;
			}
	}
	
}
void checkCavliSend_RespondFlag(void) 
{
	if(CavliSend_Respond == _SUCCESS)
	{
		CAVLI_BUSY=0;
		busy_idle=0;
		CavliSend_Respond = _INIT;
		_CavliSendStatus = _IDLE;
		CavliSendStatusCount = 0;
	}
}
void checkCavliBootStepsFlag(void)
{
	if(_CavliBootSteps == INITSTATUS)
	{
		_CavliBootStepsTimeout++;
		if(_CavliBootStepsTimeout >= 30)
		{
				_CavliBootStepsTimeout = 0;
				udf_CAVLI_CFUN();
				Cavli_ResetCount++;
		}
		if(Cavli_ResetCount == 3)
		{
				Cavli_ResetCount = 0;
				Hardware4GResetCount++;         
//            udf_Cavli_LDO_Reset();
//            Delay2(2000);
				udf_Cavli_Bootup();
				if(Hardware4GResetCount > 2)
				{
						printf("Hardware4GResetCount > 2 Reset\r\n");
						NVIC_SystemReset();
				}
		}
	}
	
//	log_info("cavli_wait = %d ",cavli_wait);
//	switch(_CavliBootSteps)
//		{
//			case SIMSWAP:	
//				log_info("_CavliBootSteps                                 :      1.SIMSWAP     ");
//			break;
//			
//			case CREG:
//				log_info("_CavliBootSteps                                 :      2.CREG     ");
//			break;
//			
//			case CGDCONT:
//				log_info("_CavliBootSteps                                 :      3.CGDCONT     ");
//			break;
//			
//			case CGPADDR:
//				log_info("_CavliBootSteps                                 :      4.CGPADDR     ");
//			break;
//			
//			case CIPMUX:
//				log_info("_CavliBootSteps                                 :      5.CIPMUX     ");
//			break;
//			
//			
//			case TCPFMT:
//				log_info("_CavliBootSteps                                 :      6.TCPFMT     ");
//			break;
//			
//			case CIPSERVER:
//				log_info("_CavliBootSteps                                 :      7.CIPSERVER     ");
//			break;
//			
//			case CIPSTATUS:
//				log_info("_CavliBootSteps                                 :      8.CIPSTATUS     ");
//			break;
//			case Cavli_Preliminary_Work_Completed:
//				log_info("_CavliBootSteps                                 :      9.Cavli_Preliminary_Work_Completed");
//			break;
//			default:
//				log_info("The '_CavliBootSteps' flag is in an abnormal state");
//			break;
//		}

//			
//		
//	switch(_CavliSendStatus)
//		{
//			case _IDLE:
//				log_info("_CavliSendStatus                                :      IDLE ");
//			break;
//			case _BUSY:
//				log_info("_CavliSendStatus                                :      BUSY ");
//			break;
//			default:
//				log_info("The '_CavliSendStatus' flag is in an abnormal state");
//			break;
//		}
	if (cavli_wait >0 && --cavli_wait == 0)
	{       
		if(_CavliSendStatus == _IDLE)
		{
				if(_CavliBootSteps != INITSTATUS && _CavliBootSteps != Cavli_Preliminary_Work_Completed)
				{
						udf_CavliBootSteps_Actions();
				}
		}
		cavli_wait = 3;	
	}
}
void checkCavliClientChannelStatus(void)
{
	uint64_t Cavlistatusendtime;
	double hoursElapsed;
	if(_CavliBootSteps == Cavli_Preliminary_Work_Completed && sendIndex == 0 && Cavli_Send == INIT)
	{
		Cavlistatusendtime = (uint64_t) now_time + RTC_CNT;
		hoursElapsed = difftime(Cavlistatusendtime, CAVLISTATUSCHECKSTARTTIME) / (CHECKCAVLITIME * 60);
		if(hoursElapsed >= 1.0)
		{
			printf("AT+CIPSTATUS\r\n");
			udf_Cavli_atcmd("AT+CIPSTATUS\r\n");
			CAVLISTATUSCHECKSTARTTIME = Cavlistatusendtime;
		}
	}
}	
void extractTcpConnectedChannels(const char *statusString, int *channels, int maxChannels, int *count) 
{
    int channel;
    char protocol[10];
    *count = 0; // Initialize the count of found channels

    while (*statusString && *count < maxChannels) {
        if (sscanf(statusString, "C:%d,%[^,],%*s", &channel, protocol) == 2) 
				{
            log_info("Checking channel: %d, protocol: %s", channel, protocol);  // Debug log
            if (strcmp(protocol, "TCP") == 0 && strstr(statusString, "CONNECTED")) 
						{
                log_info("TCP CONNECTED found on channel: %d", channel);  // Debug log
                channels[*count] = channel;
                (*count)++;
            }
        }

        // Move to the next line
        while (*statusString && *statusString != '\n') {
            statusString++;
        }
        if (*statusString == '\n') {
            statusString++;
        }
    }

    log_info("Total TCP CONNECTED channels found: %d", *count);  // Debug log
}

void periodicallyCloseClientChannels(void)
{
	int i = 0;
	char strbuf[128];
	if(ChannelCount)
	{
		printf("Closing TCP CONNECTED channels:\n");
		
    for (i = 0; i < ChannelCount; i++)
		{
				if(Client_channel != Channels[i])
				{
					sprintf(strbuf,"\r\nAT+CIPCLOSE=%d\r\n",Channels[i]);
					printf("\r\nAT+CIPCLOSE=%d\r\n",Channels[i]);
					udf_Cavli_atcmd(strbuf);
				}
    }
	}
	ChannelCount = 0;
}

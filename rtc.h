/**
 **************************************************************************
 * File Name    : rtc.h
 * Description  : This file contains all the functions prototypes for the RTC Calander.
 * Date         : 2018-01-24
 * Version      :V1.0.3
 **************************************************************************
 */
 
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __RTC_H
#define __RTC_H	    

/* Includes ------------------------------------------------------------------*/
#include "at32f4xx.h"


/*The structure of RTC Calander  -------------------------------*/
typedef struct 
{
	vu8 hour;
	vu8 min;
	vu8 sec;			
	vu16 w_year;   /* The Gregorian calendar*/
	vu8  w_month;
	vu8  w_date;
	vu8  week;		 
}_calendar_obj;					 
extern _calendar_obj calendar;	

extern u8 const mon_table[12];	//Month date table
u8 RTC_Init(void);      
u8 Is_Leap_Year(u16 year);//judeg the Leap year or Pingnian
u8 RTC_Alarm_Set(u16 syear,u8 smon,u8 sday,u8 hour,u8 min,u8 sec);
u8 RTC_Get(void);         //Update time
u8 RTC_Get_Week(u16 year,u8 month,u8 day);
u8 RTC_Set(u16 syear,u8 smon,u8 sday,u8 hour,u8 min,u8 sec);//set time		 
#endif



#include<lpc21xx.h>
#include "types.h"
void RTC_Init(void);
void GetRTCTimeInfo(s32 *hour,s32 *minute,s32 *second);
void DisplayRTCTime(u32 hour,u32 minute,u32 second);
void GetRTCDateInfo(s32 *date,s32 *month,s32 *year);
void DisplayRTCDate(u32 date,u32 month,u32 year);
//void SetRTCTimeInfo(u32 hour,u32 minute,u32 second);
//void SetRTCDateInfo(u32 date,u32 month,u32 year);
void SetRTCTime_HourInfo(u32 hour);
void SetRTCTime_MinInfo(u32 minute);
void SetRTCTime_SecInfo(u32 second);
void SetRTCDate_DateInfo(u32 date);
void SetRTCDate_MonthInfo(u32 month);
void SetRTCDate_YearInfo(u32 year);
void GetRTCDay(s32 *dow);
void DisplayRTCDay(u32 dow);
void SetRTCDay(u32 dow);

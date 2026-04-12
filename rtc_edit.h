#ifndef _RTC_EDIT_H
#define _RTC_EDIT_H

#include "types.h"

/* Global RTC variables */
extern s32 hour;
extern s32 min;
extern s32 sec;
extern s32 date;
extern s32 month;
extern s32 year;
extern s32 day;

/* setup flag from menu */
extern u8 setup_flag;


/* Function prototype */
void RTC_Edit(void);

#endif

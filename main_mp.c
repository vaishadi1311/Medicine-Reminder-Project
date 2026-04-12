#include <lpc21xx.h>
#include "RTC.h"
#include "LCD.h"
#include "KPM.h"
#include "interrupt.h"
#include "delay.h"
#include "medicine.h"
#include "menu_mp.h"

#define LED 23 // LED connected to P0.23

/* Global flag:
 Normal RTC display mode
Menu mode (user setting time/medicine)*/
u8 setup_flag=0;

//Medicine schedule arrays (declared in other file) 
extern u8 M_hour[];  // Medicine hours
extern u8 M_min[];// Medicine minutes
extern u8 cnt;// Number of medicine entries

//RTC variables
s32 hour,min,sec,date,month,year,day;

int main()
{
    s32 i;
		//Configure LED pin as output
    IODIR0 |= 1<<LED;
	  //Initialize all peripherals
    RTC_Init();  //Initialize RTC module
    Init_LCD(); //Initialize LCD
    InitKPM(); //Initialize Keypad
    Init_Interrupt(); //Initialize external interrupt (Switch)
    while(1)
    {
			/* -------- NORMAL MODE -------- */
        if(setup_flag == 0)
        {
						//Read current time from RTC
            GetRTCTimeInfo(&hour,&min,&sec);
            DisplayRTCTime(hour,min,sec);
					
						//Display time on LCD
            GetRTCDateInfo(&date,&month,&year);
            DisplayRTCDate(date,month,year);
						
						//Read and display date
            GetRTCDay(&day);
            DisplayRTCDay(day);
        }
				 /* -------- MENU MODE -------- */
        if(setup_flag == 1)
        {
            Menu();// Open menu to edit RTC or set medicine time
        }
				/* -------- MEDICINE ALERT CHECK -------- */
        for(i=0;i<cnt;i++)
        {
					  /* If current time matches stored medicine time */
            if(hour==M_hour[i] && min==M_min[i] && sec==0)
            {
                MedicineAlert(); // Trigger alert (buzzer/LED/LCD)
            }
        }

    }
}

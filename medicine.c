#include <lpc21xx.h>
#include "LCD.h"
#include "delay.h"
#include "medicine.h"
#include "KPM.h"
#include "rtc_edit.h"
#include "rtc.h"

#define LED 23        // LED/Buzzer connected to P0.23
#define M_cnt 5       // Maximum number of medicine schedules

/* Arrays to store medicine timings */
u8 M_hour[M_cnt];    // Stores hours
u8 M_min[M_cnt];     // Stores minutes

u8 cnt = 0;          // Number of medicines stored
u8 medicine_ACK = 0; // Acknowledgment flag (set by switch)

/* ---------------- MEDICINE CONFIGURATION ---------------- */
void CFG_Medicine()
{
    u8 op;
    u32 HH, MM;

    /* Display menu for medicine setup */
    CmdLCD(0x01);
    StrLCD("Set M_Time(#)");
    CmdLCD(0xC0);
    StrLCD("Exit(C)");

    /* Read user input */
    op = KeyScan();

    /* If user presses 'C', exit */
    if(op == 'C')
    {
        setup_flag = 0;
        CmdLCD(0x01);
        return;
    }

    /* Check if space is available */
    if(cnt < M_cnt)
    {
L2:
        CmdLCD(0x01);
        CmdLCD(0x80);
        StrLCD("Set Med Time");

        delay_ms(400);

        CmdLCD(0x01);
        StrLCD("HH:MM");

        CmdLCD(0xC0);

        /* Read hour and minute from keypad */
        HH = ReadNum();
        CharLCD(':');
        MM = ReadNum();

        /* ? ERROR: Wrong variables used (hour, min) */
        /* ? Should use HH and MM */
        if((hour <= 23 && hour >= 0) && (min <= 59 && min >= 0))
        {
            /* Store medicine timing */
            M_hour[cnt] = HH;
            M_min[cnt]  = MM;

            CmdLCD(0x01);
            StrLCD("Med Scd Update!");
            delay_ms(100);

            CmdLCD(0x01);
        }
        else
        {
            /* Invalid input ? retry */
            StrLCD("Invalid Input");
            delay_ms(500);

            CmdLCD(0x01);
            goto L2;
        }

        cnt++;   // Increase count
    }
}
void MedicineAlert()
{
    u16 timer = 0;

    /* Display alert message */
    CmdLCD(0x01);
    StrLCD("Take Medicine");

    /* Run alert for 60 seconds */
    while(timer < 60)
    {
        IOSET0 = 1 << LED;   // Turn ON LED/Buzzer

        /* If user presses acknowledgment switch */
        if(medicine_ACK == 1)
        {
            medicine_ACK = 0;

            CmdLCD(0x01);
            StrLCD("Medicine Taken");

            CmdLCD(0xC0);
            StrLCD("Stay Healthy!!");

            delay_ms(500);

            IOCLR0 = 1 << LED;   // Turn OFF LED/Buzzer

            CmdLCD(0x01);
            return;   // Exit function
        }

        delay_s(1);   // Wait 1 second
        timer++;      // Increase timer
    }

    /* If user did not respond within 1 minute */
    CmdLCD(0x01);
    StrLCD("Missed Dose");

    delay_ms(250);

    CmdLCD(0x01);
}

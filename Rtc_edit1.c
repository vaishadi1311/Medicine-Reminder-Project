#include "RTC.h"
#include "LCD.h"
#include "KPM.h"
#include "delay.h"
#include "rtc_edit.h"

/* Function to edit RTC Time, Date, and Day */
void RTC_Edit()
{
    u8 op, ch;

    while(1)
    {
        /* Display main RTC edit screen */
        StrLCD("Edit RTC(#)");
        CmdLCD(0xC0);
        StrLCD("Exit(C)");

        delay_ms(400);

        op = KeyScan();   // Read user input
        delay_ms(50);

        CmdLCD(0x01);     // Clear LCD

        /* Exit condition */
        if(op == 'C')
        {
            setup_flag = 0;
            return;
        }

        CmdLCD(0x01);

Menu:
        /* Menu for selecting what to edit */
        StrLCD("1.Time 2.Date");
        CmdLCD(0xC0);
        StrLCD("3.Day C.Exit");

        delay_ms(400);

        op = KeyScan();
        CmdLCD(0x01);

        switch(op)
        {
        /* ---------------- TIME UPDATE ---------------- */
        case '1':
            CmdLCD(0x01);
            StrLCD("Update Time");
            delay_ms(100);
            CmdLCD(0x01);

            while(1)
            {
L1:
                /* Time field selection */
                StrLCD("1.Hour 2.Min");
                CmdLCD(0xC0);
                StrLCD("3.Sec C.Exit");

                delay_ms(300);

                ch = KeyScan();
                CmdLCD(0x01);

                switch(ch)
                {
                case '1':
                    /* Input Hour */
                    StrLCD("Enter hour(0-23)");
                    CmdLCD(0xC0);

                    hour = ReadNum();   // Read hour
                    CmdLCD(0x01);

                    if(hour <= 23 && hour >= 0)
                        goto L1;
                    else
                    {
                        StrLCD("Invalid Hour");
                        delay_ms(500);
                        CmdLCD(0x01);
                        goto L1;
                    }

                case '2':
                    /* Input Minute */
                    StrLCD("Enter min(0-59)");
                    CmdLCD(0xC0);

                    min = ReadNum();
                    CmdLCD(0x01);

                    if(min <= 59 && min >= 0)
                        goto L1;
                    else
                    {
                        StrLCD("Invalid Min");
                        delay_ms(500);
                        CmdLCD(0x01);
                        goto L1;
                    }

                case '3':
                    /* Input Seconds */
                    StrLCD("Enter sec(0-59)");
                    CmdLCD(0xC0);

                    sec = ReadNum();
                    CmdLCD(0x01);

                    if(sec <= 59 && sec >= 0)
                    {
                        StrLCD("Time Updated!");
                        delay_ms(500);
                        CmdLCD(0x01);
                        goto L1;
                    }
                    else
                    {
                        StrLCD("Invalid Sec");
                        delay_ms(500);
                        CmdLCD(0x01);
                        goto L1;
                    }

                case 'C':
                    /* Save time to RTC and go back */
                    setup_flag = 0;

                    if((hour<=23 && hour>=0) &&
                       (min<=59 && min>=0) &&
                       (sec<=59 && sec>=0))
                    {
                        SetRTCTime_HourInfo(hour);
                        SetRTCTime_MinInfo(min);
                        SetRTCTime_SecInfo(sec);
                    }

                    goto Menu;
                }
            }

        /* ---------------- DATE UPDATE ---------------- */
        case '2':
            CmdLCD(0x01);
            StrLCD("Update Date");
            delay_ms(100);
            CmdLCD(0x01);

L2:
            StrLCD("1.Date 2.Month");
            CmdLCD(0xC0);
            StrLCD("3.Year C.Exit");

            delay_ms(300);

            ch = KeyScan();
            CmdLCD(0x01);

            switch(ch)
            {
            case '1':
                /* Input Date */
                StrLCD("Enter Date(1-31)");
                CmdLCD(0xC0);

                date = ReadNum();
                CmdLCD(0x01);

                if(date <= 31 && date >= 1)
                    goto L2;
                else
                {
                    StrLCD("Invalid Date");
                    delay_ms(500);
                    CmdLCD(0x01);
                    goto L2;
                }

            case '2':
                /* Input Month */
                StrLCD("Enter month(1-12)");
                CmdLCD(0xC0);

                month = ReadNum();
                CmdLCD(0x01);

                if(month <= 12 && month >= 1)
                    goto L2;
                else
                {
                    StrLCD("Invalid Month");
                    delay_ms(500);
                    CmdLCD(0x01);
                    goto L2;
                }

            case '3':
                /* Input Year */
                StrLCD("Enter year:");
                CmdLCD(0xC0);

                year = ReadNum();

                CmdLCD(0x01);
                StrLCD("Date Updated!");
                delay_ms(500);
                CmdLCD(0x01);

                goto L2;

            case 'C':
                /* Save date */
                setup_flag = 0;

                if((date<=31 && date>=1) &&
                   (month<=12 && month>=1))
                {
                    SetRTCDate_DateInfo(date);
                    SetRTCDate_MonthInfo(month);
                    SetRTCDate_YearInfo(year);
                }

                goto Menu;
            }

        /* ---------------- DAY UPDATE ---------------- */
        case '3':
            CmdLCD(0x01);
            StrLCD("0SUN..6SAT");
            delay_ms(300);

            CmdLCD(0x01);
            StrLCD("Day 0-6:");
            CmdLCD(0xC0);

            day = ReadNum();   // Read day

            CmdLCD(0x01);

            if(day <= 6)
            {
                SetRTCDay(day);   // Set RTC day
            }
            else
            {
                StrLCD("Invalid!!");
                delay_ms(500);
                CmdLCD(0x01);
                goto Menu;
            }

            StrLCD("RTC Updated!");
            delay_ms(500);
            CmdLCD(0x01);
            break;

        /* ---------------- EXIT ---------------- */
        case 'C':
            setup_flag = 0;
            return;
        }
    }
}

#include<lpc21xx.h>

//system clock and peripheral block macros
#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK  (CCLK/4)

//RTC prescaler calculation macros
//RTC requires 32.768 KHz clock for 1sec increment
//PREINT and PREFRAC register divides PCLK to generate 32.768 KHz
//PREINT=int (PCLK/32768)-1;
//PREFRAC=PCLK-((PREINT+1)*32768);
#define PREINT_VAL (int) ((PCLK/32768)-1)
#define PREFRAC_VAL  (PCLK-((PREINT_VAL+1)*32768))

//RTC control Register (CCR) Bit Definition
//Bit->0=clock Enable:1--Enable RTC counter;    0--Disable RTC counter;
#define RTC_ENABLE  (1<<0)
//Bit->1=clock Reset:1--Reset RTC counter;          0--Normal Operation;
#define RTC_RESET   (1<<1)

//ONLY for LPC2148
//Bit 4 clock source are select
//1-->Use External 32.768 KHz Oscillator
//0-->Use internal PCLK as RTC clock Source
#define RTC_CLKSRC (1<<4)

//for replacing the dow in week[][4]
#define SUN 0
#define MON 1
#define TUE 2
#define WED 3
#define THU 4
#define FRI 5
#define SAT 6

#define _LPC2148

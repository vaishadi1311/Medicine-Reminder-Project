#include "LCD.h"
#include "KPM.h"
#include "rtc_edit.h"
#include "medicine.h"
#include "delay.h"

void Menu()
{
    u8 op; // Variable to store user input from keypad
	//Clear LCD and display menu options
    CmdLCD(0x01); // Clear display
    CmdLCD(0x80); // First row, first column
    StrLCD("1.RTC 2.MED"); // Option 1: RTC edit, Option 2: Medicine setup
    CmdLCD(0xC0); 
    StrLCD("C.EXIT *.Backspc");// Instructions for user
		delay_ms(500);
	 //Read key from keypad
  	op = KeyScan();
		CmdLCD(0x01);
  
    switch(op)
    {
        case '1':
            RTC_Edit();// Call function to edit RTC time/date
            setup_flag = 0; // Return to normal mode after editing
            break;

        case '2':
            CFG_Medicine(); // Call function to configure medicine schedule
            break;

        case 'C':
            CmdLCD(0x01);// Clear LCD
            StrLCD("Exited");// Display exit message
            delay_ms(100);
            setup_flag = 0;// Return to normal RTC display mode
						CmdLCD(0x01);  // Clear LCD again
            break;
    }
}

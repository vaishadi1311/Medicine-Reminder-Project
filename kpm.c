#include <LPC21xx.H>
#include "types.h"
#include "kpm_defines.h"
#include "lcd.h"
#define SSETBIT(WORD,BITPOS) (WORD=1<<BITPOS)
#define SCLRBIT(WORD,BITPOS) (WORD=1<<BITPOS)
#define WNIBBLE(WORD,SBITPOS,NIBBLE) WORD=(WORD&~(0XF<<SBITPOS))|(NIBBLE<<SBITPOS)
#define RNIBBLE(WORD,SBITPOS) ((WORD>>SBITPOS)&15)
#define RBIT(WORD,BITPOS) ((WORD>>BITPOS)&1)

//Keypad lookup table (4x4 matrix keypad)
/*u8 kpmLUT[4][4]={{'1','2','3','A'},
									{'4','5','6','B'},
									{'7','8','9','C'},
									{'*','0','=','D'}};*/
u8 kpmLUT[4][4]={{'7','8','9'.'/'},{'4','5','6','*'},{'1','2','3'.'-'},{'C','0','=','+'}};

/* Initialize Keypad:
   Set ROW pins as output
   Columns are input*/
void InitKPM(void)
{
	WNIBBLE(IODIR1,ROW0,15);// Make ROW0�ROW3 as output
}

/*Check if any key is pressed (column detection)
 If any column goes LOW ? key is pressed*/

u32 ColScan(void)
{
	return((RNIBBLE(IOPIN1,COL0)<15)?0:1);
}

//Identify which row is active
u32 RowCheck(void)
{
	u32 rno;
	for(rno=0; rno<4; rno++)
	{
		WNIBBLE(IOPIN1,ROW0,~(1<<rno)); // Activate one row at a time
		if(ColScan()==0)// If column detects press
		{
			break; // Row found
		}
	}
	// Reset rows to default state
	WNIBBLE(IOPIN1,ROW0,0x0);
	return rno; // Return row number
}

//Identify which column is active
u32 ColCheck(void)
{
	u32 cno;
	for(cno=0; cno<4; cno++)
	{
		if(RBIT(IOPIN1,(COL0+cno))==0) // Check which column is LOW
		{
			break;
		}
	}
	return cno; // Return column number
}

//Main Keypad Scanning Function
u32 KeyScan(void)
{
	u32 rno,cno,keyv;
	//wait for switch press
	while(ColScan());
	//find the row_no
	rno=RowCheck();
	//find the col_no
	cno=ColCheck();
	//get the key value using kpmLUT
	keyv=kpmLUT[rno][cno];
	//wait for switch release
	while(!ColScan());
	return keyv;
}

//Function to read multi-digit number from keypad 
u32 ReadNum(void)
{
	u8 key;
	s32 sum=0;
	while(1)
	{
	key=KeyScan(); // Get key input
		if(key>='0'&&key<='9') //If numeric key (0�9)
		{
			CharLCD(key); // Display on LCD
			sum=(sum*10)+(key-'0');// Build number
			
		}
		 //Backspace functionality using '*'
		 else if(key == '*')               
        {
            if(sum > 0)
            {
                sum = sum / 10;// Remove last digit     
                CmdLCD(0x10); // Move cursor left          
                CharLCD(' '); //Erase character         
                CmdLCD(0x10); // Move cursor left again            
            }
        }
		// '=' key used as ENTER
		else if(key=='=')
		{
			break; // End input
		}
		
	}
	return sum; // Return final number

}

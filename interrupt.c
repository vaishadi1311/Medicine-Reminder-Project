#include <lpc21xx.h>
#include "types.h"
#include "interrupt_defines.h"
extern u8 setup_flag;
extern u8 medicine_ACK;
//u8 setup_flag = 0;
//u8 medicine_ACK = 0;
void eint0_isr(void) __irq;
void eint1_isr(void) __irq;

void Init_Interrupt()
{
	 //Configure P0.1 and P0.3 as EINT0 and EINT1 as input pins
	//clear bit pair 2&3 ,6&7 without affecting other bits
    PINSEL0&=((u32)~(3<<2))|((u32)~(3<<6));
	//update bit2&3,bit4&5 for EINT0,EINT1
	//pin function
	PINSEL0|=EINT0_INPUT_PIN|EINT1_INPUT_PIN;

    //Enable interrupts in VIC through channel 
    VICIntEnable = (1<<EINT0_VIC_CHNO) | (1<<EINT1_VIC_CHNO);

    //configure EINT0 as IRQ with highest priority (0)
    VICVectCntl0=(1<<5)|EINT0_VIC_CHNO;
		//load eint0_isr address into LUT sfr
		VICVectAddr0=(u32)eint0_isr;

    //configure EINT1 as V.IRQ with next highest priority (1)
    VICVectCntl1=(1<<5)|EINT1_VIC_CHNO;
		//load eint1_isr address into LUT sfr
		VICVectAddr1=(u32)eint1_isr;

		//Cfg EINT0,EINT1 as edge triggered interrupt
		EXTMODE=((1<<0)|(1<<1));
		 //configured EINT0,EINT1 as falling edge triggerd
	  //EXTPOLAR=0; //default
}
void eint0_isr(void) __irq
{
	setup_flag=1;
	//clear EINT0 Status in Ext Int Peripheral
	EXTINT=1<<0;
	//clear EINT0 status in VIC peripheral
	VICVectAddr=0;
}
void eint1_isr(void) __irq
{
	medicine_ACK=1;
	//clear EINT1 Status in Ext Int Peripheral
	EXTINT=1<<1;
	//clear EINT1 status in VIC peripheral
	VICVectAddr=0;
}

#include <LPC21xx.h>
#include "header.h"

void eint0_Handler(void) __irq
{
	flag ^= 1; ;
	EXTINT = 1;
	VICVectAddr = 0;
}

void config_vic_for_eint0(void)
{
	PINSEL1 |= 0x00000001;
	EXTMODE = 1;
	EXTPOLAR = 0;
	VICIntSelect = 0;
	VICVectAddr0 = (u32)eint0_Handler;
	VICVectCntl0 = 14 | (1<<5);
	VICIntEnable = (1<<14);
}
/* P0.16 -> EINT0 */
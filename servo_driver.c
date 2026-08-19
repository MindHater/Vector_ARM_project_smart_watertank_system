#include <LPC21xx.h>
#include "header.h"

void servo_init(void)
{
	/* P0.7 -> PWM2 */

	PINSEL0 |= (2<<14);
	PWMTCR = 0x02;		// Reset PWM Timer
	PWMPR = 14;			// 1us Timer
	PWMMR0 = 20000;		// 20ms Period
	PWMMR2 = 1500;		// 1.5ms (90 Degree)
	PWMMCR = (1<<1);
	PWMPCR = (1<<10);
	PWMLER = (1<<0) | (1<<2);
	PWMTCR = 0x09;		// Enable PWM
}

void servo_0deg(void)
{
    PWMMR2 = 1000;           // 1 ms pulse
    PWMLER = (1<<2);
}

void servo_90deg(void)
{
    PWMMR2 = 1500;           // 1.5 ms pulse
    PWMLER = (1<<2);
}

void servo_180deg(void)
{
    PWMMR2 = 2000;           // 2 ms pulse
    PWMLER = (1<<2);
}


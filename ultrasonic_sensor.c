#include <LPC21xx.h>
#include "header.h"

#define TRIG   (1<<10)      // P0.10
#define ECHO   (1<<11)      // P0.11

void ultrasonic_init(void)
{
    PINSEL0 &= ~((3<<20) | (3<<22));   // P0.10 & P0.11 GPIO

    IODIR0 |= TRIG;      
    IODIR0 &= ~ECHO;       

    IOCLR0 = TRIG;
}

unsigned int ultrasonic_read(void)
{
    unsigned int duration;
    float distance;
		unsigned int timeout = 60000;

    IOCLR0 = TRIG;
    delay_us(2);

    IOSET0 = TRIG;
    delay_us(10);

    IOCLR0 = TRIG;
    while(!(IOPIN0 & ECHO))
    {
        if(--timeout == 0)
            return 0;
    }
	
    T0TCR = 0x02;
    T0PR = 59;
    T0TC = 0;
    T0TCR = 0x01;
    while(IOPIN0 & ECHO)
    {
        if(--timeout == 0)
        {
            T0TCR = 0;
            return 0;
        }
    }	
    duration = T0TC;
    T0TCR = 0x00;
    distance = (duration * 0.0343f) / 2.0f;
    return (unsigned int)distance;
}

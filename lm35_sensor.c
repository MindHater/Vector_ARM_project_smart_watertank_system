#include <LPC21xx.h>
#include "header.h"

unsigned int lm35_sensor(void)
{
	unsigned int value;
	unsigned int temp;

	value = adc_read(2);

	temp = (value * 330) / 1023;

	return temp;
}



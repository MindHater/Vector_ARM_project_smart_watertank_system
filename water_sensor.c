#include <LPC21xx.h>
#include "header.h"

unsigned int water_sensor(void)
{
	unsigned int value;
	unsigned int level;
	value = adc_read(1);
	level = (value * 100) / 1023;
	return level;
}


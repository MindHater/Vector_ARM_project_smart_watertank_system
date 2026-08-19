/* rtc_driver.c */

#include <LPC21xx.h>
#include "header.h"

void rtc_set_time(u8 hr, u8 min, u8 sec)
{
	i2c_write(0xD0,0x02,hr);
	i2c_write(0xD0,0x01,min);
	i2c_write(0xD0,0x00,sec);
}

void rtc_get_time(u8 *hr,u8 *min,u8 *sec)
{
	*hr = i2c_read(0xD1,0x02);
	*min = i2c_read(0xD1,0x01);
	*sec = i2c_read(0xD1,0x00);
}

void rtc_set_date(u8 date,u8 month,u8 year)
{
	i2c_write(0xD0,0x04,date);
	i2c_write(0xD0,0x05,month);
	i2c_write(0xD0,0x06,year);
}

void rtc_get_date(u8 *date,u8 *month,u8 *year)
{
	*date = i2c_read(0xD1,0x04);
	*month = i2c_read(0xD1,0x05);
	*year = i2c_read(0xD1,0x06);
}


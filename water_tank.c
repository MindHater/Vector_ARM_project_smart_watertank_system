#include <LPC21xx.h>
#include "header.h"

#define RED     (1<<17)
#define ORANGE  (1<<18)
#define GREEN   (1<<19)

#define BUZZER  (1<<21)

#define SW2   (1<<12)
#define SW3   (1<<13)

u8 h,m,s;

void water_tank(void)
{
	unsigned int water;
	unsigned int temp;
	unsigned int distance;
	u8 pump_status;

	CAN1 msg;

	water = water_sensor();
	temp = lm35_sensor();
	distance = ultrasonic_read();
	
	rtc_get_time(&h,&m,&s);

	eeprom_write(0x00,water);
	eeprom_write(0x01,temp);
	eeprom_write(0x03,distance);

	if(water < 30)
		eeprom_write(0x02,1);
	else
		eeprom_write(0x02,0);
	
	if(flag == 0)
	{
			//AUTO MODE 

			if(water < 30)
			{
					relay_on();
					pump_status = 1;
					servo_180deg();

					IOSET0 = RED;
					IOCLR0 = GREEN | ORANGE;
			}
			else if(water < 80)
			{
					relay_off();
					pump_status = 0;
					servo_90deg();

					IOSET0 = ORANGE;
					IOCLR0 = GREEN | RED;
			}
			else
			{
					relay_off();
					pump_status = 0;
					servo_0deg();

					IOSET0 = GREEN;
					IOCLR0 = RED | ORANGE;
			}
	}
	else
	{
			//MANUAL MODE

			if(!(IOPIN0 & SW2))
			{
					relay_on();
					pump_status = 1;
					servo_180deg();
			}

			if(!(IOPIN0 & SW3))
			{
					relay_off();
					pump_status = 0;
					servo_0deg();
			}
	}

	if((water < 30) || (temp > 45))
	{
		IOSET0 = BUZZER;
	}
	else
	{
		IOCLR0 = BUZZER;
	}
	
	//Water Level 

	msg.id = 0x101;
	msg.dlc = 1;
	msg.rtr = 0;
	msg.ff = 0;
	msg.byteA = water;
	msg.byteB = 0;

	can1_tx(msg);

	//Temperature

	msg.id = 0x102;
	msg.dlc = 1;
	msg.rtr = 0;
	msg.ff = 0;
	msg.byteA = temp;
	msg.byteB = 0;

	can1_tx(msg);

	//Distance

	msg.id = 0x103;
	msg.dlc = 1;
	msg.rtr = 0;
	msg.ff = 0;
	msg.byteA = distance;
	msg.byteB = 0;

	can1_tx(msg);
	
	//Pump status
	
	msg.id = 0x104;
	msg.dlc = 1;
	msg.rtr = 0;
	msg.ff = 0;
	msg.byteA = pump_status;
	msg.byteB = 0;

	can1_tx(msg);

	lcd_cmd(0x01);

	lcd_cmd(0x80);

	lcd_string("W:");
	lcd_integer(water);
	lcd_string("% ");

	lcd_string("T:");
	lcd_integer(temp);
	lcd_data('C');

	lcd_cmd(0xC0);

	lcd_string("D:");
	lcd_integer(distance);
	lcd_string("cm ");

	if(water < 30)
		lcd_string("P:ON");
	else
		lcd_string("P:OFF");

	uart0_tx_string("\r\n");
	uart0_tx_string("=====================================\r\n");
	uart0_tx_string(" SMART WATER TANK MANAGEMENT SYSTEM\r\n");
	uart0_tx_string("=====================================\r\n");

	uart0_tx_string("Project Status : RUNNING\r\n\r\n");
	
	uart0_tx_string("Mode : ");

	if(flag == 0)
			uart0_tx_string("AUTO\r\n\r\n");
	else
			uart0_tx_string("MANUAL\r\n\r\n");

	uart0_tx_string("Water Level : ");
	uart0_tx_integer(water);
	uart0_tx_string("%\r\n");

	uart0_tx_string("Distance : ");
	uart0_tx_integer(distance);
	uart0_tx_string(" cm\r\n");

	uart0_tx_string("Temperature : ");
	uart0_tx_integer(temp);
	uart0_tx_string(" C\r\n\r\n");

	/* Pump Status */

	uart0_tx_string("Pump Status : ");

	if(pump_status)
		uart0_tx_string("ON\r\n");
	else
		uart0_tx_string("OFF\r\n");

	/* Relay Status */

	uart0_tx_string("Relay Status : ");

	if(pump_status)
		uart0_tx_string("ON\r\n");
	else
		uart0_tx_string("OFF\r\n");

	/* Valve Status */

	uart0_tx_string("Valve Status : ");

	if(water < 30)
		uart0_tx_string("OPEN\r\n");
	else if(water < 80)
		uart0_tx_string("HALF OPEN\r\n");
	else
		uart0_tx_string("CLOSED\r\n");

	uart0_tx_string("WiFi Status : NOT CONNECTED\r\n");
	uart0_tx_string("Cloud Status : NOT UPDATED\r\n");


	uart0_tx_string("\r\n");

	/* RTC */

	uart0_tx_string("RTC Time : ");

	uart0_tx((h/16)+48);
	uart0_tx((h%16)+48);
	uart0_tx(':');

	uart0_tx((m/16)+48);
	uart0_tx((m%16)+48);
	uart0_tx(':');

	uart0_tx((s/16)+48);
	uart0_tx((s%16)+48);

	uart0_tx_string("\r\n\r\n");

	/* EEPROM */

	uart0_tx_string("EEPROM Status : DATA SAVED\r\n");

	/* CAN */

	uart0_tx_string("CAN Status : ACTIVE\r\n");

	uart0_tx_string("\r\n");

	/* System Status */

	if(water < 30)
	{
		uart0_tx_string("Warning : LOW WATER LEVEL\r\n");
	}
	if(temp > 45)
	{
		uart0_tx_string("Warning : HIGH TEMP LEVEL\r\n");
	}
	else if(water >= 80)
	{
		uart0_tx_string("Message : TANK FULL\r\n");
	}
	else
	{
		uart0_tx_string("System Status : NORMAL\r\n");
	}
	

	uart0_tx_string("-------------------------------------\r\n");
	uart0_tx_string("Monitoring...\r\n");

	delay_sec(1);
}


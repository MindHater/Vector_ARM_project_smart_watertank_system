#include <LPC21xx.h>
#include "header.h"

#define RED     (1<<17)
#define ORANGE  (1<<18)
#define GREEN   (1<<19)

#define BUZZER  (1<<21)

#define SW2   (1<<12)
#define SW3   (1<<13)

int main()
{
    IODIR0 |= RED | ORANGE | GREEN | BUZZER;

    lcd_init();
    uart0_init(9600);
    adc_init();
    i2c_init();

    servo_init();
    relay_init();
    ultrasonic_init();

    can1_init();                

    config_vic_for_eint0();
		flag =0;
		IODIR0 &= ~(SW2 | SW3);

//  rtc_set_time(0x10,0x30,0x00);
//  rtc_set_date(0x04,0x08,0x26);

    lcd_cmd(0x01);
    lcd_cmd(0x80);
    lcd_string("SMART WATER");
    lcd_cmd(0xC0);
    lcd_string("TANK SYSTEM");

    uart0_tx_string("\r\n");
    uart0_tx_string("=====================================\r\n");
    uart0_tx_string(" SMART WATER TANK MANAGEMENT SYSTEM\r\n");
    uart0_tx_string("=====================================\r\n");
	
    delay_sec(1);

    while(1)
    {
        water_tank();
    }
}



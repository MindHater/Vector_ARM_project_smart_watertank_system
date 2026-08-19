#include <LPC21xx.h>

typedef unsigned char u8;
typedef unsigned int u32;

/******** Delay ********/
void delay_ms(unsigned int ms);
void delay_sec(unsigned int sec);
void delay_us(unsigned int us);

/******** LCD ********/
void lcd_init(void);
void lcd_cmd(unsigned int cmd);
void lcd_data(unsigned char data);
void lcd_string(char *ptr);
void lcd_integer(int num);
void lcd_float(float f);
void lcd_cgram(void);

/******** UART ********/
void uart0_init(unsigned int baud);
void uart0_tx(unsigned char data);
unsigned char uart0_rx(void);
void uart0_tx_string(char *ptr);
void uart0_tx_integer(int num);
void uart0_tx_float(float f);
void uart0_binary(int num);
int uart0_rx_integer(void);
float uart0_rx_float(void);
void uart0_rx_string(char *p,int size);
void uart0_tx_hex(int num);
void uart0_tx_octal(int num);

/******** ADC ********/
void adc_init(void);
unsigned int adc_read(unsigned char ch);

/******** I2C ********/
void i2c_init(void);
void i2c_write(u8 sa,u8 mr,u8 data);
u8 i2c_read(u8 sa,u8 mr);

/******** SPI ********/

#define CS0 (1<<7)

void spi0_init(void);
u8 spi0(u8 data);

/******** CAN ********/

typedef struct
{
	u32 id;
	u8 dlc;
	u8 rtr;
	u8 ff;
	u32 byteA;
	u32 byteB;

}CAN1;

void can1_init(void);
void can1_tx(CAN1 v);
void can1_rx(CAN1 *ptr);
void config_vic_for_can1(void);

/******** EINT0 ********/

extern volatile u8 flag;

void config_vic_for_eint0(void);

/******** Servo ********/

void servo_init(void);
void servo_0deg(void);
void servo_90deg(void);
void servo_180deg(void);

/******** Relay ********/

void relay_init(void);
void relay_on(void);
void relay_off(void);

/******** Water Sensor ********/

unsigned int water_sensor(void);

/******** LM35 Sensor ********/

unsigned int lm35_sensor(void);

/******** Ultrasonic Sensor ********/

void ultrasonic_init(void);
unsigned int ultrasonic_read(void);

/******** EEPROM ********/

void eeprom_write(unsigned int addr, u8 data);
u8 eeprom_read(unsigned int addr);

/******** ESP-01 ********/

extern char Wifi_Status[20];
extern char Cloud_Status[20];

void esp01_init(void);

u8 wifi_connect(void);

u8 thingspeak_update(unsigned int water,unsigned int temp,unsigned int distance);

/******** RTC ********/

void rtc_set_time(u8 hr,u8 min,u8 sec);
void rtc_get_time(u8 *hr,u8 *min,u8 *sec);
void rtc_set_date(u8 date,u8 month,u8 year);
void rtc_get_date(u8 *date,u8 *month,u8 *year);

/******** Water Tank ********/

void water_tank(void);



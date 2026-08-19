#include <LPC21xx.h>
#include <string.h>
#include <stdio.h>
#include "header.h"

#define WIFI_SSID      "Meet"
#define WIFI_PASSWORD  "12345678"
#define API_KEY        "DJU2P3LEFJE3V3ZT"

char Wifi_Status[20];
char Cloud_Status[20];

static void esp_send(char *cmd)
{
	uart0_tx_string(cmd);
	delay_ms(1000);
}

void esp01_init(void)
{
	strcpy(Wifi_Status,"DISCONNECTED");
	strcpy(Cloud_Status,"NOT UPDATED");

	uart0_tx_string("\r\n");
	uart0_tx_string("Initializing ESP8266...\r\n");

	esp_send("AT\r\n");

	esp_send("AT+CWMODE=1\r\n");

	uart0_tx_string("ESP Ready\r\n");
}

u8 wifi_connect(void)
{
	char cmd[100];

	uart0_tx_string("Connecting WiFi...\r\n");

	sprintf(cmd,
			"AT+CWJAP=\"%s\",\"%s\"\r\n",
			WIFI_SSID,
			WIFI_PASSWORD);

	esp_send(cmd);

	strcpy(Wifi_Status,"CONNECTED");

	uart0_tx_string("WiFi Connected\r\n");

	return 1;
}

u8 thingspeak_update(unsigned int water,
					 unsigned int temp,
					 unsigned int distance)
{
	char cmd[250];

	uart0_tx_string("Uploading Data...\r\n");

	/* Open TCP Connection */

	esp_send("AT+CIPMUX=0\r\n");

	esp_send("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");

	/* HTTP GET Request */

	sprintf(cmd,
		"GET /update?api_key=%s&field1=%u&field2=%u&field3=%u\r\n",
		API_KEY,
		water,
		temp,
		distance);

	/* Send Length */

	esp_send("AT+CIPSEND=100\r\n");

	/* Send Data */

	esp_send(cmd);

	/* Close Connection */

	esp_send("AT+CIPCLOSE\r\n");

	strcpy(Cloud_Status,"UPDATED");

	uart0_tx_string("ThingSpeak Updated\r\n");

	return 1;
}

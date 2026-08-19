#include <LPC21xx.h>
#include "header.h"

void eeprom_write(unsigned int addr, u8 data)
{
    i2c_write(0xA0, addr, data);
    delay_ms(10);
}

u8 eeprom_read(unsigned int addr)
{
    return i2c_read(0xA1, addr);
}


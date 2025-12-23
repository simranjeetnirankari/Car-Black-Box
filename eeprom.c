/*
 * File:         eeprom.c
 * Author:       Simranjeet Nirankari
 * Description : EEPROM function definitions
 * Created on :  6 January, 2025, 1:31 PM
 */


#include <xc.h>
#include "main.h"
#include "eeprom.h"
#include "rtc.h"

//FUNCTION DEFINATION FOR WRITE EXTERNAL EEPROM
void write_external_eeprom(unsigned char address, unsigned char data)
{
    i2c_start();
    i2c_write(SLAVE_WRITE_E);
    i2c_write(address);
    i2c_write(data);
    i2c_stop();
    for (unsigned int wait = 3000;wait--;);
}
//FUNCTION DEFINATION FOR READ EXTERNAL EEPROM
unsigned char read_external_eeprom(unsigned char address)
{
    unsigned char data;

    i2c_start();
    i2c_write(SLAVE_WRITE_E);
    i2c_write(address);
    i2c_rep_start();
    i2c_write(SLAVE_READ_E);
    data = i2c_read();
    i2c_stop();

    return data;
}
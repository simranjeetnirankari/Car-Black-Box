/* 
 * File:         eeprom.h
 * Author:       Simranjeet Nirankari
 * Description : eeprom function prototypes and enum 
 * Created on :  6 January, 2025, 1:31 PM
 */

#ifndef EEPROM_H
#define	EEPROM_H

#ifdef	__cplusplus
extern "C" {
#endif

//void write_internal_eeprom(unsigned char address, unsigned char data); 
//unsigned char read_internal_eeprom(unsigned char address);

#define SLAVE_READ_E		0xA1
#define SLAVE_WRITE_E		0xA0


void write_external_eeprom(unsigned char address,  unsigned char data);
unsigned char read_external_eeprom(unsigned char address);

#ifdef	__cplusplus
}
#endif

#endif	/* EEPROM_H */


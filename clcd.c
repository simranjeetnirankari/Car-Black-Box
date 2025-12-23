/*
 * File:         clcd.c
 * Author:       Simranjeet Nirankari
 * Description : clcd function definitions
 * Created on :  31 December, 2024, 2:25 PM
 */


#include <xc.h>
#include "clcd.h"

//FUNCTION DEFINATION FOR CLCD WRITE
void clcd_write(unsigned char byte, unsigned char control_bit)
{
	CLCD_RS = control_bit;
	CLCD_PORT = byte;

	/* Should be atleast 200ns */
	CLCD_EN = HI;
	CLCD_EN = LO;
    //RD7 as input pin
	PORT_DIR = INPUT;
    //microcontroller write to lcd 
	CLCD_RW = HI;
    //rs set to instruction
	CLCD_RS = INSTRUCTION_COMMAND;                   // = 0;
    //providing clock pulse
	do
	{
		CLCD_EN = HI;
		CLCD_EN = LO;
	} while (CLCD_BUSY);
    //RW as write mode
	CLCD_RW = LO;
    //Setting D7 as output pin
	PORT_DIR = OUTPUT;
}
//CONFIGURATION OF CLCD 
void init_clcd()
{
	/* Set PortD as output port for CLCD data */
	TRISD = 0x00;
	/* Set PortC as output port for CLCD control */
	TRISC = TRISC & 0xF8; // TRISC0 = TRISC1 = TRISC2 = 0;

	CLCD_RW = LO; //RW as write mode

	
     /* Startup Time for the CLCD controller */
    __delay_ms(30);
    
    /* The CLCD Startup Sequence */
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(4100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(1); 
    
    CURSOR_HOME;         //clcd_write(0x02, 0)
    __delay_us(100);
    TWO_LINE_5x8_MATRIX_8_BIT;   //clcd_write(0x38, 0)
    __delay_us(100);
    CLEAR_DISP_SCREEN;          //clcd_write(0x01, 0)
    __delay_us(500);
    DISP_ON_AND_CURSOR_OFF;   //clcd_write(0x0C, 0)
    __delay_us(100);
}
//CONDITION FOR PRINTING A STRING ON CLCD
void clcd_print(const unsigned char *data, unsigned char addr)
{
	clcd_write(addr, INSTRUCTION_COMMAND);
	while (*data != '\0')
	{
		clcd_write(*data++, DATA_COMMAND);
	}
}
//CONDITION FOR PRINTING A CHARACTER ON CLCD
void clcd_putch(const unsigned char data, unsigned char addr)
{
	clcd_write(addr, INSTRUCTION_COMMAND);    //TELLING WHERE TO PRINT
	clcd_write(data, DATA_COMMAND);     //TELLING WHAT TO PRINT
}


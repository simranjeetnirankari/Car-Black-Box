/*
 * File:         adc.c
 * Author:       Simranjeet Nirankari
 * Description : ADC function definitions
 * Created on :  2 January, 2025, 2:34 PM
 */


#include <xc.h>

//ADC CONFIGURATION
void init_adc_config(void) {
    
    // SELECTING CHANNEL FOUR FOR POTENTIOMENTER
    CHS3 = 0;
    CHS2 = 1;
    CHS1 = 0;
    CHS0 = 0;
    //NO CONVERSION
    GO = 0;
    //ADC ENABLE
    ADON = 1;
    //NO REFRENCE VOLTAGE
    VCFG1 = 0;
    VCFG0 = 0;
    //MAKE AN4 AS ANALOG
    PCFG3 = 1;
    PCFG2 = 0;
    PCFG1 = 1;
    PCFG0 = 0;
    //0.625 Mhz OF CLOCK 
    ADCS2 = 0;
    ADCS1 = 1;
    ADCS0 = 0;
    //AQUISITION TIME 8 TAD(12.89 MICROSECOND)
    ACQT2 = 1;
    ACQT1 = 0;
    ACQT0 = 0;
    //RIGHT JUSTIFIED
    ADFM = 1;
    //TO AVOID GARBAGE VALUE IN REGISTER
    ADRESH = ADRESL = 0X00;
}

unsigned short read_adc()
{
    //INITIATE CONVERSION
    GO = 1;
    //WAIT TILL CONVERSION COMPLETES
    while(GO);
    //FETCH VALUE FROM REGISTER
    return ADRESL | (ADRESH << 8);
}

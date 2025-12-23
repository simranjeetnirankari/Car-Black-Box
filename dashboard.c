/*
 * File:         dashboard.c
 * Author:       Simranjeet Nirankari
 * Description : Dashboard function definitions
 * Created on :  31 December, 2024, 2:27 PM
 */


#include <xc.h>
#include "clcd.h"
#include "matrix_keypad.h"
#include"main.h"
#include "eeprom.h"
#include"rtc.h"
#include "uart.h"

//GLOBAL VARIABLES USED IN THE PROGRAM
uint i = 0;
uchar clock_reg[3];

//FUNCTION TO DISPLAY THE REAL TIME CLOCK 
void display_time(void) {

    clcd_putch(time[0], LINE2(0));
    clcd_putch(time[1], LINE2(1));
    clcd_putch(':', LINE2(2));

    clcd_putch(time[3], LINE2(3));
    clcd_putch(time[4], LINE2(4));
    clcd_putch(':', LINE2(5));

    clcd_putch(time[6], LINE2(6));
    clcd_putch(time[7], LINE2(7));

    //STORING THE DATA IN LOG_STR STRING
    log_str[0] = time[0];
    log_str[1] = time[1];

    log_str[2] = time[3];
    log_str[3] = time[4];

    log_str[4] = time[6];
    log_str[5] = time[7];

}
//FUNCTION TO GET THE REAL TIME CLOCK
static void get_time(void) {
    //READING THE VALUE OF MIN, HOUR AND SECOND FROM read_ds1307() FUNCTION
    clock_reg[0] = read_ds1307(HOUR_ADDR);
    clock_reg[1] = read_ds1307(MIN_ADDR);
    clock_reg[2] = read_ds1307(SEC_ADDR);
    
    //STORING THE GET DATA IN TIME STRING 
    if (clock_reg[0] & 0x40) {
        time[0] = '0' + ((clock_reg[0] >> 4) & 0x01);
        time[1] = '0' + (clock_reg[0] & 0x0F);
    } else {
        time[0] = '0' + ((clock_reg[0] >> 4) & 0x03);
        time[1] = '0' + (clock_reg[0] & 0x0F);
    }
    
    time[2] = ':';
    time[3] = '0' + ((clock_reg[1] >> 4) & 0x0F);
    time[4] = '0' + (clock_reg[1] & 0x0F);
    time[5] = ':';
    time[6] = '0' + ((clock_reg[2] >> 4) & 0x0F);
    time[7] = '0' + (clock_reg[2] & 0x0F);
    time[8] = '\0';
}

//FUNCTION FOR CONFIGURATION OF THE RTC
void init_config_rtc(void) {
    init_i2c();
    init_ds1307();
}

//FUNCTION TO DISPLAY THE CURRENT BLACK BOX INFO./LOG
void display_log(ushort adc) {
    get_time();  //FUNCTION CALL TO GET THE REAL TIME CLOCK
    display_time();     //FUNCTION CALL TO SHOW THE REAL TIME CLOCK
    clcd_print("  TIME    EV  SP", LINE1(0));   //OUTLINES OF THE LOGS
    set_gear(); //FUNCTION CALL TO SHOW THE GEAR VALUE
    set_speed(adc);  //FUNCTION CALL TO SHOW THE SPEED VALUE

}

//FUNCTION TO STORE AND SET THE CURRENT VALUE OF GEAR
void set_gear() {

    //CONDITIONS FOR SETTING/STORING THE GEAR VALUE, ACCORING TO THE KEY VALUE
    if (key == 1 && i != 7) {
        i = 7;
        log_str[6] = gear[i][0];
        log_str[7] = gear[i][1];
        store_log();
    } else if (key == 2) {
        if (i == 7) {
            i = 1;
            log_str[6] = gear[i][0];
            log_str[7] = gear[i][1];
            store_log();
        } else if (i < 6) {
            i++;
            log_str[6] = gear[i][0];
            log_str[7] = gear[i][1];
            store_log();
        }

    } else if (key == 3) {
        if (i == 7) {
            i = 1;
            log_str[6] = gear[i][0];
            log_str[7] = gear[i][1];
            store_log();
        } else if (i > 1) {
            i--;
            log_str[6] = gear[i][0];
            log_str[7] = gear[i][1];
            store_log();
        }

    }
    //STORING THE CURRENT GEAR VALUE IN THE LOG_STR STRING
    log_str[6] = gear[i][0];
    log_str[7] = gear[i][1];
    //DISPLAYING THE CURRENT GEAR 
    clcd_print(gear[i], LINE2(10));

}

//FUNCTION TO STORE THE CURRENT SPEED USING POTENTIOMETER

void set_speed(ushort adc) {
    // LOCAL VARIABLES USED INSIDE THE FUNCTION
    uint speed = 0;
    //SETTING THE SPEED ACCORDING TO ADC VALUE
    speed = adc / 10; 
    //DISPLAYING THE CURRENT SPEED AND STORING IT IN THE LOG_STR STRING
    if (speed >= 0 && speed <= 99) {
        clcd_putch((speed / 10) + '0', LINE2(14));
        clcd_putch((speed % 10) + '0', LINE2(15));
        log_str[8] = (speed / 10) + '0';
        log_str[9] = (speed % 10) + '0';
    }
    else if (speed > 99) //CONDITION FOR MAXIMUM SPEED
    {
        clcd_putch('9', LINE2(14));
        clcd_putch('9', LINE2(15));

        log_str[8] = '9';
        log_str[9] = '9';
    }
}

//FUNCTION TO STORE THE DATA IN EEPROM

void store_log() {
    uint j = 0; // LOCAL VARIABLES USED INSIDE THE FUNCTION
    //CONDITION TO RESET THE ADDRESS IF IT REACHES THE ADDRESS RANGE
    if (adr > 99) {
        adr = 0;
    }
    //LOOP TO READ THE DATA FROM EEPROM
    for (j = 0; j <= 9; j++) {
        write_external_eeprom(adr++, log_str[j]);
    }
    //TAKING THE COUNT VARIABLE TO TRACK THE NO. OF LOGS STORED IN MEMORY
    if (memory_count <= 10) {
        memory_count++;
    }
    //COUNT VARIABLE TO TRACK THE NO. OF OVERWRITTEN DATA STORED
    if (memory_count > 10) {
        if(store_count++ == 9)
        {
            store_count = 0;
        }
    }

}

//FUNCTION TO READ DATA FROM EEPROM

void check_log(uchar(*str1)[15]) {

    uint j = 0, k = 0; //LOCAL VARIABLES USED INSIDE THE FUNCTION
    //CONDITION TO CHECK THE OVERRITE DATA 
    if (store_count != 0) {
        adr_i = store_count * 10; //SETTING THE ADDRESS TO THE PREVIOUSLY STORED DATA
    }
    //LOOP TO STORE THE DATA IN 2-D STRING FROM EEPROM
    for (j = 0; j < 10; j++) {
        for (k = 0; k < 14; k++) {
            if ((k == 2) || (k == 5)) {
                str1[j][k] = ':';
            } else if ((k == 8) || (k == 11)) {
                str1[j][k] = ' ';
            } else {
                str1[j][k] = read_external_eeprom(adr_i);
                adr_i++;
            }
            if (adr_i > 99) {
                adr_i = 0; //RESETS THE ADDRESS IF IT REACHES THE ADDRESS RANGE
            }
        }
        str1[j][14] = '\0';
    }
}

/*
 * File:         main.c
 * Author:       Simranjeet Nirankari
 * Description : Designing a black box system that is used to log all the critical events 
 *               like the gear shifts with current speed and time.With the feature of viewing, 
 *               clearing, downloading the saved logs and also setting the time.
 * Created on :  31 December, 2024, 2:06 PM
 */


#include <xc.h>
#include "main.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "eeprom.h"
#include "uart.h"
#include "rtc.h"

//CONFIGURATION OF THE PERIPHERALS
void init_config() {
    state = DASHBOARD; //INITIAL/DEFAULT STATE
    init_clcd(); //CLCD CONFIGURATION
    init_matrix_keypad(); //MATRIX KEYPAD CONFIGURATION
    init_adc_config(); //ADC CONFIGURATION
    init_config_rtc();  // I2C CONFIGURATION
    init_uart(); //UART CONFIGURATION
}

void main(void) {

    init_config(); //FUNCTION CALL FOR INITIALIZING PERIPHERAL CONFIGURATION
    //LOCAL VARIABLES USED IN THE PROGRAM
    ushort adc; 
    uint flag = 0;
    uchar str[] = "                ";
    //SUPER LOOP
    while (1) {
        //FNCTION CALL TO read_matrix_keypad FUNCTION TO GET THE VALUE OF SWITCH PRESSED
        key = read_matrix_keypad(1);
        //CONDITION FOR SWITCHING TO MAIN MENU
        if (key == 11) {
            // TO KEEP TRACK OF NO. OF TIMES SW11 IS PRESSED
            count++;
            //CONDITION FOR SWITCHING TO MAIN MENU FROM SET TIME FIELDS
            if (state == SET_TIME) {
                //FUNCTION CALL TO SET THE FIELDS AND GO BACK TO MAIN MENU FIELDS
                my_time_set();
                state = MAIN_MENU;
                //RESETTING THE VARIABLES AFTER SWITCHING THE STATE
                select_flag = 0;
                count = 1;
                star = 0;
                scroll_count = 0;
                st = 0; //SET TIME VARIABLE
            } else {
                state = MAIN_MENU;
            }
            //RESETTING THE FLAG VALUE AFTER SWITCHING THE STATE
            flag = !flag;

        }
        //CONDITION FOR SWITCHING TO DASHBOARD
        if (key == 12) {
            if (state == DASHBOARD) {
                state = DASHBOARD;
            }
            //CONDITION FOR SWITCHING TO MAIN MENU FROM MAIN MENU FIELDS
            else if (state != MAIN_MENU) {
                state = MAIN_MENU;
                select_flag = 0;
                count = 1;
            } 
            // CONDITION TO RETURN TO DASHBOARD FROM MAIN MENU
            else if (state == MAIN_MENU) {
                state = DASHBOARD;
                count = 0;
            }
            //RESETTING THE VARIABLES AFTER SWITCHING THE STATE
            scroll_count = 0;
            star = 0;
            st = 0;
            j = 0;
            flag = !flag;
        }
        //CONDITION FOR CLEARING THE SCREEN AFTER THE STATE CHANGED
        if (flag == 1) {
            clcd_print(str, LINE1(1));
            clcd_print(str, LINE2(1));
            flag = !flag;
        }
        //READING POTENTIOMETER VALUE FOR SPEED
        adc = read_adc();
        //CONDITION FOR SELECTING THE STATE 
        switch (state) {
            case DASHBOARD:
            {
                display_log(adc); //FUNCTION CALL FOR THE DISPLAY_LOG FUNCTION
                break;
            }
            case MAIN_MENU:
            {
                log_options(); //FUNCTION CALL FOR THE LOG_OPTIONS FUNCTION
                break;
            }
            case VIEW_LOG:
            {
                view_log(); //FUNCTION CALL FOR THE VIEW_LOG FUNCTION
                break;
            }
            case CLEAR_LOG:
            {
                clear_log(); //FUNCTION CALL FOR THE CLEAR_LOG FUNCTION
                break;
            }
            case DOWNLOAD_LOG:
            {
                download_log(); //FUNCTION CALL FOR THE DOWNLOAD_LOG FUNCTION
                break;
            }
            case SET_TIME:
            {
                set_time(); //FUNCTION CALL FOR THE SET_TIME FUNCTION
                break;
            }
        }
    }
    return;
}

/*
 * File:         main_menu.c
 * Author:       Simranjeet Nirankari
 * Description : Main menu function definitions
 * Created on :  7 January, 2025, 2:24 PM
 */


#include <xc.h>
#include<stdlib.h>
#include "clcd.h"
#include "matrix_keypad.h"
#include"main.h"
#include "eeprom.h"
#include "uart.h"
#include"rtc.h"
//FLAG VARIABLE USED IN THE PROGRAM
uint key_flag = 0;

//FUNCTION TO DISPLAY THE MAIN MENU OPTIONS

void log_options() {
    if (count == 2) //COUNT FOR ENTERING INTO THE PARTICULAR FUNCTION
    {
        select_flag = 1; //FLAG VARIABLE TO ENTER THE PARTICULAR OPTION/STATE SELECTED
    }
    //SETTING THE FLAG VALUE ACCORDING TO THE KEY VALUE
    if (key == 2) {
        key_flag = 0;
    } else if (key == 1) {
        key_flag = 1;
    }
    //SETTING THE STAR VALUE ACCORDING TO THE KEY VALUE AND THE CURRENT VALUE OF STAR 
    if ((star == 0) && (key == 2)) {
        star++;
    }
    if ((star == 1) && (key == 1)) {
        star--;
    }
    //DISPLAYING THE STAR TO REPRESENT THE CURRENT STATE/ OPTION
    if (star == 0) {
        clcd_putch('*', LINE1(0));
        clcd_putch(' ', LINE2(0));
    } else if (star == 1) {
        clcd_putch('*', LINE2(0));
        clcd_putch(' ', LINE1(0));
    }

    //SCROLLING THE OPTIONS ACCORDING TO THE KEY VALUE AND THE VALUE OF STAR 
    if ((star == 1) && (key == 2)) {
        if (scroll_count < 3) {
            scroll_count++;
        }
    }
    if ((star == 0) && (key == 1)) {
        if (scroll_count > 0) {
            scroll_count--;
        }
    }

    //CONDITION FOR VIEW LOG OPTION/STATE
    if ((scroll_count == 0)) {
        clcd_print(state_op[0], LINE1(1)); //PRINTING VIEW LOG
        clcd_print(state_op[1], LINE2(1)); //PRINTING CLEAR LOG
        if ((scroll_count == 0) && (select_flag == 1)) {
            state = VIEW_LOG; //SET THE STATE TO VIEW_LOG
            check_log(str_d); //FUNCTION CALL TO GET THE DATA FROM EEPROM
        }
    }       
    //CONDITIONS FOR CLEAR LOG OPTION/STATE
    else if ((scroll_count == 1) && (key_flag == 0)) {
        clcd_print(state_op[0], LINE1(1)); //PRINTING VIEW LOG
        clcd_print(state_op[1], LINE2(1)); //PRINTING CLEAR LOG
        if ((scroll_count == 1) && (select_flag == 1)) {
            state = CLEAR_LOG; //SET THE STATE TO CLEAR_LOG 
        }
    } 
    else if ((scroll_count == 1) && (key_flag == 1)) {
        clcd_print(state_op[1], LINE1(1)); //PRINTING CLEAR LOG
        clcd_print(state_op[2], LINE2(1)); //PRINTING DOWNLOAD LOG
        if ((scroll_count == 1) && (select_flag == 1)) {
            state = CLEAR_LOG; //SET THE STATE TO CLEAR_LOG 
        }
    //CONDITIONS FOR DOWNLOAD LOG OPTION/STATE
    } else if ((scroll_count == 2) && (key_flag == 0)) {
        clcd_print(state_op[1], LINE1(1)); //PRINTING CLEAR LOG
        clcd_print(state_op[2], LINE2(1)); //PRINTING DOWNLOAD LOG
        if ((scroll_count == 2) && (select_flag == 1)) {
            o_flag = 1;     //SETTING THE VALUE OF FLAG TO ONE FOR DISPLAYING THE DOWNLOADED LOG ONCE 
            state = DOWNLOAD_LOG;   //SET THE STATE TO DOWNLOAD_LOG 
            check_log(str_d);       //FUNCTION CALL TO GET THE DATA FROM EEPROM
        }
    } else if ((scroll_count == 2) && (key_flag == 1)) {
        clcd_print(state_op[2], LINE1(1));
        clcd_print(state_op[3], LINE2(1));
        if ((scroll_count == 2) && (select_flag == 1)) {
            o_flag = 1;     //SETTINF THE VALUE OF FLAG TO ONE FOR DISPLAYING THE DOWNLOADED LOG ONCE 
            state = DOWNLOAD_LOG;       //SET THE STATE TO DOWNLOAD_LOG 
            check_log(str_d); //FUNCTION CALL TO GET THE DATA FROM EEPROM
        }
    //CONDITIONS FOR SET TIME OPTION/STATE
    } else if ((scroll_count == 3)) {
        clcd_print(state_op[2], LINE1(1));
        clcd_print(state_op[3], LINE2(1));
        if ((scroll_count == 3) && (select_flag == 1)) {
            st++;       //INCREMENTING THE SET TIME VARIABLE VALUE FOR SWITCHING THE HR, MIN, AND SEC FIELDS
            state = SET_TIME;       //SET THE STATE TO SET TIME
            //INITIALIZING THE VARIABLES WITH THE CURRENT TIME DISPLAYED
            hr = (((time[0] - '0') *10) + (time[1] - '0'));
            min = (((time[3] - '0') *10) + (time[4] - '0'));
            sec = (((time[6] - '0') *10) + (time[7] - '0'));

            clcd_print("                ", LINE2(0));

        }
    }

}

//FUNCTION DEFINITION TO DISPLAY ALL THE SAVED LOGS
void view_log() {
    //CONDITION FOR NO LOGS PRESENT
    if (memory_count == 0) {
        clcd_print("NO LOGS         ", LINE1(0));
        clcd_print("  TO DISPLAY :( ", LINE2(0));

        if (++wait == 1000) {
            clcd_print("                ", LINE1(0));
            clcd_print("                ", LINE2(0));
            state = MAIN_MENU;
            select_flag = 0;
            count = 1;
            wait = 0;
            j = 0;
            scroll_count = 0;
            star = 0;
        }
    } 
    //CONDITION FOR SAVED LOGS TO BE DISPLAYED
    else {
        clcd_print("# VIEW LOG      ", LINE1(0));
        //CONDITION FOR SCROLLING DOWN
        if (key == 2) {
            if ((j < (memory_count - 1) && (j < 9))) {
                j++;
            }
        }
        //CONDITION FOR SCROLLING UP
        if (key == 1) {
            if (j > 0) {
                j--;
            }
        }
    //DISPLAYING INDEX WITH THE LOG ON CLCD
        clcd_putch(j + '0', LINE2(0));
        clcd_print(str_d[j], LINE2(2));
    }
}
//FUNCTION DEFINITION TO DELETE ALL THE SAVED LOGS
void clear_log() {

    clcd_print("Clearing logs...", LINE1(0));
    clcd_print("Just a minute   ", LINE2(0));

    memory_count = 0;
    store_count = 0;
    adr_i = 0x00; // RESETTING THE READING ADDRESS
    adr = 0x00; // RESETTING THE WRITING ADDRESS
    if (++wait == 1000) {
        clcd_print("                ", LINE1(0));
        clcd_print("                ", LINE2(0));
        state = MAIN_MENU;  //SETTING THE STATE BACK TO MAIN MENU AFTER CLEARING ALL THE LOGS
        //RESETTING ALL THE VARIABLES AFTER CLEARING ALL THE LOGS
        select_flag = 0;
        count = 1;
        wait = 0;
        j = 0;
        scroll_count = 0;
        star = 0;
    }
}
//FUNCTION DEFINITION TO DOWNLOAD ALL THE SAVED LOGS
void download_log() {
    uint n;
    //CONDITION FOR NO LOGS PRESENT
    if (memory_count == 0) {
        clcd_print("NO LOGS         ", LINE1(0));
        clcd_print(" TO DOWNLOAD    ", LINE2(0));
        //CHECKING THE VALUE OF FLAG FOR DISPLAYING ONCE 
        if (o_flag == 1) {
            puts("NO LOGS TO DOWNLOAD.  \n\r");
            o_flag = 0;
        }
        if (++wait == 1000) {
            clcd_print("                ", LINE1(0));
            clcd_print("                ", LINE2(0));
            state = MAIN_MENU;      //SETTING THE STATE BACK TO MAIN MENU AGAIN AFTER OPERATION BEING DONE
            //RESETTING ALL THE VARIABLES 
            select_flag = 0;
            count = 1;
            wait = 0;
            scroll_count = 0;
            star = 0;
        }
    } 
    //CONDITION FOR SAVED LOGS TO BE DOWNLOADED
    else {
        clcd_print("Downloading.... ", LINE1(0));
        clcd_print("Through UART... ", LINE2(0));
        //CHECKING THE VALUE OF FLAG FOR DISPLAYING ONCE 
        if (o_flag == 1) {
            puts("NO.   TIME   EV SP \n\r");

            for (n = 0; n < memory_count; n++) {
                if (n < 10) {
                    putchar(n + '0');
                    puts("   ");
                    puts(str_d[n]);  //PRINTING THE DOWNLOADED LOGS ON TERA TERM
                    //CONDITION FOR NEW LINE AND REWIND 
                    putchar('\n');
                    putchar('\r');
                }
            }
            //RESETTING FLAG VALUE
            o_flag = 0;
        }

        if (++wait == 1000) {
            clcd_print("                ", LINE1(0));
            clcd_print("                ", LINE2(0));
            state = MAIN_MENU;      //SETTING THE STATE BACK TO MAIN MENU AGAIN AFTER OPERATION BEING DONE
            //RESETTING ALL THE VARIABLES 
            select_flag = 0;
            count = 1;
            wait = 0;
            scroll_count = 0;
            star = 0;
        }
    }

}
//FUNCTION DEFINITION TO SET TIME
void set_time() {
    clcd_print("HH:MM:SS        ", LINE1(0));
    //CONDITION TO SET HOUR FIELD
    if (st == 1) {
        //CONDITION FOR BLINKING THE SELECTED FIELD 
        if (++delay_h == 500) {
            blink = !blink;
            if (blink == 1) {
                clcd_putch((hr / 10) + '0', LINE2(0));
                clcd_putch((hr % 10) + '0', LINE2(1));
            }
            if (blink == 0) {
                clcd_putch(' ', LINE2(0));
                clcd_putch(' ', LINE2(1));
            }
            delay_h = 0;
        }
        clcd_putch(':', LINE2(2));
        clcd_putch((min / 10) + '0', LINE2(3));
        clcd_putch((min % 10) + '0', LINE2(4));
        clcd_putch(':', LINE2(5));
        clcd_putch((sec / 10) + '0', LINE2(6));
        clcd_putch((sec % 10) + '0', LINE2(7));
        //CONDITION FOR INCREMENTING THE HOUR
        if (key == 1) {
            hr++;
            if (hr > 23) {
                hr = 0;
            }
        }
    } 
    //CONDITION TO SET MINUTE FIELD
    else if (st == 2) {

        clcd_putch((hr / 10) + '0', LINE2(0));
        clcd_putch((hr % 10) + '0', LINE2(1));
        clcd_putch(':', LINE2(2));
        //CONDITION FOR BLINKING THE SELECTED FIELD 
        if (++delay_m == 500) {
            blink = !blink;
            if (blink == 1) {
                clcd_putch((min / 10) + '0', LINE2(3));
                clcd_putch((min % 10) + '0', LINE2(4));
            }
            if (blink == 0) {
                clcd_putch(' ', LINE2(3));
                clcd_putch(' ', LINE2(4));
            }
            delay_m = 0;
        }
        clcd_putch(':', LINE2(5));
        clcd_putch((sec / 10) + '0', LINE2(6));
        clcd_putch((sec % 10) + '0', LINE2(7));
        //CONDITION FOR INCREMENTING THE MINUTE
        if (key == 1) {
            min++;
            if (min > 59) {
                min = 0;  //RESETTING VARIABLE WHEN REACES THE VLAUE GREATER THAN 59
            }

        }
    } 
    //CONDITION TO SET SECOND FIELD
    else if (st == 3) {
        clcd_putch((hr / 10) + '0', LINE2(0));
        clcd_putch((hr % 10) + '0', LINE2(1));
        clcd_putch(':', LINE2(2));
        clcd_putch((min / 10) + '0', LINE2(3));
        clcd_putch((min % 10) + '0', LINE2(4));
        clcd_putch(':', LINE2(5));
        //CONDITION FOR BLINKING THE SELECTED FIELD 
        if (++delay_s == 500) {
            blink = !blink;
            if (blink == 1) {
                clcd_putch((sec / 10) + '0', LINE2(6));
                clcd_putch((sec % 10) + '0', LINE2(7));
            }
            if (blink == 0) {
                clcd_putch(' ', LINE2(6));
                clcd_putch(' ', LINE2(7));
            }
            delay_s = 0;
        }
        //CONDITION FOR INCREMENTING THE SECOND
        if (key == 1) {
            sec++;
            if (sec > 59) {
                sec = 0;    //RESETTING VARIABLE WHEN REACES THE VLAUE GREATER THAN 59
            }
        }
    }
    //CONDITION FOR SWITICHING TIME FIELDS
    if (key == 2) {
        st++;
        if (st > 3) {
            st = 1;     //RESETTING SET TIME VARIABLE 
        }
    }


}
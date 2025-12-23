/* 
 * File:         main.h
 * Author:       Simranjeet Nirankari
 * Description : Function prototypes, enums and declaration of global variables
 * Created on :  31 December, 2024, 2:11 PM
 */

#ifndef MAIN_H
#define	MAIN_H

#ifdef	__cplusplus
extern "C" {
#endif

    typedef unsigned int uint;
    typedef unsigned char uchar;
    typedef unsigned short ushort;

    uint star = 0; // STAR CURSOR VARIABLE
    uchar adr_i = 0x00; //READING ADDRESS
    uint adr = 0x00; //WRITTING ADDRESS
    uchar key; //VARIABLE TO TAKE THE VALUE OF KEY FROM THE FUNCTION
    uint scroll_count, count = 0, cout_main = 0, memory_count = 0, store_count = 0, st = 0; //VARIABLE TO KEEP TRACK OF ITERATIONS
    uint select_flag = 0, o_flag = 0; //FLAG VARIABLES USED IN THE PROGRAM TO SELECT THE STATE AND TO SHOW THE OUTPUT ON TERA TERM ONCE
    uchar str_d[10][15]; //STRING TO STORE THE DATA FROM EEPROM
    uint j = 0;
    uint min = 0x00, hr = 0x00, sec = 0x00; //TIME VARIABLES
    uint wait = 0, delay_h = 0, delay_m = 0, delay_s = 0, blink = 0; //DELAY VARIABLES
    char str[11]; //EMPTY STRING TO CLEAR THE SCREEN
    uchar time[9]; // STRING TO STORE TIME
    char log_str[10]; //STORES LOG INFO
    char *gear[] = {"ON", "GN", "G1", "G2", "G3", "G4", "GR", "C "}; //GEAR STRING
    char *state_op[] = {"  VIEW LOG      ", "  CLEAR LOG     ", "  DOWNLOAD LOG  ", "  SET TIME     "}; //STATE STRING

    // ENUMS FOR EVERY STATE
    typedef enum {
        DASHBOARD,
        MAIN_MENU,
        VIEW_LOG,
        CLEAR_LOG,
        DOWNLOAD_LOG,
        SET_TIME
    } Option;
    // VARIABLE TO SELECT THE STATE
    Option state;


    // FUNCTION PROTOTYPES USED IN THE PROGRAM

    void display_log(ushort adc);
    void set_gear();
    void set_speed(ushort adc);

    unsigned short read_adc();
    void init_adc_config(void);

    void check_log(uchar(*str1)[]);
    void store_log();

    void log_options();

    void view_log();
    void clear_log();
    void download_log();
    void set_time();

    void init_config_rtc(void);
    static void get_time(void);
    void display_time(void);




#ifdef	__cplusplus
}
#endif

#endif	/* MAIN_H */


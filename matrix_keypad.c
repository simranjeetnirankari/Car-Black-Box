/*
 * File:         matrix_keypad.c
 * Author:       Simranjeet Nirankari
 * Description : Matrix keypad function definitions
 * Created on :  31 December, 2024, 2:51 PM
 */


#include <xc.h>

//INITIAL CONFIGURATION OF MATRIX KEYPAD
void init_matrix_keypad()
{
    TRISB = 0x1E; //PORTB CONFIGURATION
    RBPU = 0;   //REGISTER B PULL UP
    RB5 = RB6 = RB7 = 1; // CONFIGURATION TO AVOID UNWANTED SWITCH PRESS
}

//FUNCTION TO RETURN THE VALUE OF SWITCH PRESSED ON MATRIX KEYPAD
unsigned char scan_key()
{
    RB5 = 0;
    RB6 = RB7 = 1;
    
    if(RB1 == 0)
        return 1;
    if(RB2 == 0)
        return 4;
    if(RB3 == 0)
        return 7;
    if(RB4 == 0)
        return 10;
    
    RB6 = 0;
    RB5 = RB7 = 1;
    
    if(RB1 == 0)
        return 2;
    if(RB2 == 0)
        return 5;
    if(RB3 == 0)
        return 8;
    if(RB4 == 0)
        return 11;
    
    RB7 = 0;
    RB6 = RB5 = 1;
    
    if(RB1 == 0)
        return 3;
    if(RB2 == 0)
        return 6;
    if(RB3 == 0)
        return 9;
    if(RB4 == 0)
        return 12;
    return 0xFF;
}

//FUNCTION THE PASS THE KEY VAlUE TO THE CALL IN SUPER LOOP
unsigned char read_matrix_keypad(unsigned char detection)
{
    static unsigned char once = 1;
    unsigned char key = scan_key();
    if(detection == 0)//LEVEL
    {
        return key;
    }
    if(detection == 1)//EDGE
    {
        if(key != 0xFF && once)
        {
            once = 0;
            return key;
        }
        else if(key == 0xFF)
        {
            once = 1;
        }
        return 0xFF;
    }
}
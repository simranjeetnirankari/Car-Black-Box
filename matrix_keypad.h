/* 
 * File:         matrix_keypad.h
 * Author:       Simranjeet Nirankari
 * Description : Matrix keypad function prototypes and enum 
 * Created on :  31 December, 2024, 2:51 PM
 */

#ifndef MATRIX_KEYPAD_H
#define	MATRIX_KEYPAD_H

#ifdef	__cplusplus
extern "C" {
#endif


void init_matrix_keypad();
unsigned char scan_key();
unsigned char read_matrix_keypad(unsigned char detection);

#ifdef	__cplusplus
}
#endif

#endif	/* MATRIX_KEYPAD_H */


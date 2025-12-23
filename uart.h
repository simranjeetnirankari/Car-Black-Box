/* 
 * File:         uart.h
 * Author:       Simranjeet Nirankari
 * Description : UART function prototypes and enum 
 * Created on :  16 January, 2025, 2:18 PM
 */

#ifndef UART_H
#define	UART_H

#ifdef	__cplusplus
extern "C" {
#endif

//
//#ifndef SCI_H
//#define SCI_H

#define RX_PIN					TRISC7
#define TX_PIN					TRISC6

void init_uart(void);
void putchar(unsigned char byte);
int puts(const char *s);
unsigned char getch(void);
unsigned char getch_with_timeout(unsigned short max_time);
unsigned char getche(void);
//init_config_uart();

#ifdef	__cplusplus
}
#endif

#endif	/* UART_H */


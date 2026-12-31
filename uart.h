/* 
 * File:   uart.h
 * Author: divya
 *
 */

#ifndef UART_H
#define	UART_H
#define FOSC                20000000
void init_uart(unsigned long baud);
void uart_putchar(unsigned char ch);
unsigned char uart_getchar(void);
void uart_puts(const char *s);

#endif	/* UART_H */


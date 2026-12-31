/*
 * File:   uart.c
 * Author:divya
 *
 */


#include "main.h"

void init_uart(unsigned long baud)
{
    TRISC6 = 1;
    TRISC7 = 1;

    BRGH = 1;
    SYNC = 0;
    SPBRG = (unsigned char)((FOSC / (16 * baud)) - 1);

    SPEN = 1;
    TXEN = 1;
    CREN = 1;
}

unsigned char uart_getchar(void)
{
    while(!RCIF)
    {
        continue;
    }

    return RCREG;       /* reading RCREG clears RCIF */
}

void uart_putchar(unsigned char ch)
{
    while(!TXIF)
    {
        continue;
    }

    TXREG = ch;         /* writing TXREG clears TXIF */
}

void uart_puts(const char *s)
{
    while(*s)
    {
        uart_putchar((unsigned char)*s++);
    }
}

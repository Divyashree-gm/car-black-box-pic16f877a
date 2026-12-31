/*
 * File:   download_log.c
 * Author: divya
 *
 */


#include "main.h"

extern unsigned char event_count;

void download_log(void)
{
    char log[11];

    if(event_count == 0)
    {
        uart_puts("NO LOGS\r\n");

        return;
    }

    uart_puts("#  TIME       E   SP\r\n");

    for(int i = 0; i < event_count; i++)
    {
        read_event(i, log);

        uart_putchar(i + '0');

        uart_puts("  ");

        uart_putchar(log[0]);
        uart_putchar(log[1]);
        uart_putchar(':');

        uart_putchar(log[2]);
        uart_putchar(log[3]);
        uart_putchar(':');

        uart_putchar(log[4]);
        uart_putchar(log[5]);

        uart_puts("   ");

        uart_putchar(log[6]);
        uart_putchar(log[7]);

        uart_puts("  ");

        uart_putchar(log[8]);
        uart_putchar(log[9]);

        uart_puts("\r\n");
    }
}
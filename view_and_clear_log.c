/*
 * File:   view_and_clear_log.c
 * Author: divya
 *
 */


#include "main.h"

extern unsigned char event_count;
extern unsigned char write_index;
extern unsigned char oldest_index; 


void clear_log(void)
{
    event_count = 0;
    write_index = 0;
    oldest_index = 0;

    save_log_info();

    clcd_clear();

    clcd_print("LOGS CLEARED", LINE1(0));

    __delay_ms(1000);
}
void read_event(unsigned char event_no, char *log)
{
    unsigned char actual_index;
    unsigned char addr;

    actual_index = (oldest_index + event_no) % 10;

    addr = actual_index * 10;

    for(int i = 0; i < 10; i++)
    {
        log[i] = read_external_eeprom(addr + i);
    }

    log[10] = '\0';
}

void display_log(unsigned char event_no)
{
    char log[11];

    read_event(event_no, log);

    clcd_print("# TIME     EV SP", LINE1(0));

    clcd_putch(event_no + '0', LINE2(0));

    clcd_putch(log[0], LINE2(2));
    clcd_putch(log[1], LINE2(3));

    clcd_putch(':', LINE2(4));

    clcd_putch(log[2], LINE2(5));
    clcd_putch(log[3], LINE2(6));

    clcd_putch(':', LINE2(7));

    clcd_putch(log[4], LINE2(8));
    clcd_putch(log[5], LINE2(9));

    clcd_putch(log[6], LINE2(11));
    clcd_putch(log[7], LINE2(12));

    clcd_putch(log[8], LINE2(14));
    clcd_putch(log[9], LINE2(15));
}
unsigned char view_logs(unsigned char key)
{
    static unsigned char event_no = 0;

    if(event_count == 0)
    {
        clcd_print("NO LOGS", LINE1(0));
        __delay_ms(3000);
        return 1;
    }

    if(event_no >= event_count)
    {
        event_no = 0;
    }

    if(key == SW4)
    {
        event_no++;

        if(event_no >= event_count)
        {
            event_no = 0;
        }
    }

    if(key == SW5)
    {
        if(event_no == 0)
        {
            event_no = event_count - 1;
        }
        else
        {
            event_no--;
        }
    }

    if(key == SW1)
    {
        event_no = 0;
        clcd_clear();
        return 1;
    }

    display_log(event_no);

    return 0;
}



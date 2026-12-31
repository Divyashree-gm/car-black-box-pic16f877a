/*
 * File:   delete_log.c
 * Author: divya
 *
 */


#include "main.h"

extern unsigned char event_count;
extern unsigned char write_index;
extern unsigned char oldest_index; 
extern unsigned char mode;

void delete_event(unsigned char event_no)
{
    char log[11];
    unsigned char addr;

    if(event_count == 0)
    {
        return;
    }

    if(event_no >= event_count)
    {
        return;
    }

    for(int i = event_no; i < event_count - 1; i++)
    {
        read_event(i + 1, log);

        addr = ((oldest_index + i) % 10) * 10;

        for(int j = 0; j < 10; j++)
        {
            write_external_eeprom(addr + j, log[j]);
        }
    }

    addr = ((oldest_index + event_count - 1) % 10) * 10;

    for(int i = 0; i < 10; i++)
    {
        write_external_eeprom(addr + i, ' ');
    }

    event_count--;

    write_index = (oldest_index + event_count) % 10;

    save_log_info();
}
unsigned char delete_logs(unsigned char key)
{
    static unsigned char event_no = 0;

    if(event_count == 0)
    {
        clcd_print("NO LOGS FOUND ", LINE1(0));

        if(key == SW1)
        {
            return 1;
        }

        return 0;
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

    else if(key == SW5)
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

    else if(key == SW3)
    {
        delete_event(event_no);

        clcd_clear();
        clcd_print("LOG DELETED   ", LINE1(0));

        __delay_ms(1000);

        if(event_no >= event_count)
        {
            if(event_count > 0)
            {
                event_no = event_count - 1;
            }
            else
            {
                event_no = 0;
                mode = MODE_MENU;
            }
        }

        clcd_clear();
    }

    else if(key == SW1)
    {
        event_no = 0;

        clcd_clear();

        return 1;
    }

    if(event_count > 0)
    {
        display_log(event_no);
    }
    else
    {
        clcd_clear();
        clcd_print("NO LOGS FOUND ", LINE1(0));
    }

    return 0;
}
/*
 * File:   set_time.c
 * Author: divya
 *
 */


#include "main.h"

extern char time[9];
char dummy_time[9];
static unsigned char field = 2;
static unsigned int count = 0;

void load_dummy_time(void)
{
    field = 2;
    count = 0;

    for(int i = 0; i < 9; i++)
    {
        dummy_time[i] = time[i];
    }
}

void increment_time(unsigned char field)
{
    unsigned char value;

    if(field == 0)
    {
        value = ((dummy_time[0] - '0') * 10) +
                (dummy_time[1] - '0');

        value++;

        if(value >= 24)
        {
            value = 0;
        }

        dummy_time[0] = (value / 10) + '0';
        dummy_time[1] = (value % 10) + '0';
    }

    else if(field == 1)
    {
        value = ((dummy_time[3] - '0') * 10) +
                (dummy_time[4] - '0');

        value++;

        if(value >= 60)
        {
            value = 0;
        }

        dummy_time[3] = (value / 10) + '0';
        dummy_time[4] = (value % 10) + '0';
    }

    else if(field == 2)
    {
        value = ((dummy_time[6] - '0') * 10) +
                (dummy_time[7] - '0');

        value++;

        if(value >= 60)
        {
            value = 0;
        }

        dummy_time[6] = (value / 10) + '0';
        dummy_time[7] = (value % 10) + '0';
    }
}
void decrement_time(unsigned char field)
{
    unsigned char value;

    if(field == 0)
    {
        value = ((dummy_time[0] - '0') * 10) +
                (dummy_time[1] - '0');

        if(value == 0)
        {
            value = 23;
        }
        else
        {
            value--;
        }

        dummy_time[0] = (value / 10) + '0';
        dummy_time[1] = (value % 10) + '0';
    }

    else if(field == 1)
    {
        value = ((dummy_time[3] - '0') * 10) +
                (dummy_time[4] - '0');

        if(value == 0)
        {
            value = 59;
        }
        else
        {
            value--;
        }

        dummy_time[3] = (value / 10) + '0';
        dummy_time[4] = (value % 10) + '0';
    }

    else if(field == 2)
    {
        value = ((dummy_time[6] - '0') * 10) +
                (dummy_time[7] - '0');

        if(value == 0)
        {
            value = 59;
        }
        else
        {
            value--;
        }

        dummy_time[6] = (value / 10) + '0';
        dummy_time[7] = (value % 10) + '0';
    }
}
unsigned char set_time(unsigned char key)
{
    count++;

    if(count >= 10)
    {
        count = 0;
    }

    clcd_print("SET TIME", LINE1(0));

    clcd_print(dummy_time, LINE2(0));

    if(field == 0)
    {
        if(count >= 5)
        {
            clcd_putch(' ', LINE2(0));
            clcd_putch(' ', LINE2(1));
        }
    }

    else if(field == 1)
    {
        if(count >= 5)
        {
            clcd_putch(' ', LINE2(3));
            clcd_putch(' ', LINE2(4));
        }
    }

    else if(field == 2)
    {
        if(count >= 5)
        {
            clcd_putch(' ', LINE2(6));
            clcd_putch(' ', LINE2(7));
        }
    }

    if(key == SW5)
    {
        if(field == 0)
        {
            field = 2;
        }
        else
        {
            field--;
        }

        count = 0;
    }

    else if(key == SW4)
    {
        increment_time(field);

        count = 0;
    }

    else if(key == SW3)
    {
        decrement_time(field);

        count = 0;
    }

    else if(key == SW2)
    {
        write_ds1307(HOUR_ADDR,
                    (((dummy_time[0] - '0') << 4) |
                     (dummy_time[1] - '0')));

        write_ds1307(MIN_ADDR,
                    (((dummy_time[3] - '0') << 4) |
                     (dummy_time[4] - '0')));

        write_ds1307(SEC_ADDR,
                    ((((dummy_time[6] - '0') << 4) |
                     (dummy_time[7] - '0')) & 0x7F));

        field = 2;

        clcd_clear();

        clcd_print("TIME UPDATED", LINE1(1));

        __delay_ms(500);

        return 1;
    }

    else if(key == SW1)
    {
        field = 2;

        clcd_clear();

        return 2;
    }

    return 0;
}
/*
 * File:   change_password.c
 * Author: divya
 *
 */


#include "main.h"

extern char pass[5];
char new_passwd[5];
char confirm_passwd[5];
static unsigned char index = 0;
static unsigned char state = 0;

void reset_change_password(void)
{
    index = 0;
    state = 0;
}

unsigned char change_password(unsigned char key)
{
    static unsigned int delay = 0;

    delay++;

    if(delay >= 20)
    {
        delay = 0;
    }

    if(state == 0)
    {
        clcd_print("NEW PASSWORD", LINE1(0));

        if(delay < 10)
        {
            clcd_putch('_', LINE2(index));
        }
        else
        {
            clcd_putch(' ', LINE2(index));
        }

        if(key == SW4)
        {
            if(index < 4)
            {
                new_passwd[index] = '1';

                clcd_putch('*', LINE2(index));

                index++;
            }
        }

        else if(key == SW5)
        {
            if(index < 4)
            {
                new_passwd[index] = '0';

                clcd_putch('*', LINE2(index));

                index++;
            }
        }

        if(index == 4)
        {
            new_passwd[4] = '\0';

            index = 0;

            clcd_clear();

            state = 1;
        }
    }

    else if(state == 1)
    {
        clcd_print("CONFIRM PASS", LINE1(0));

        if(delay < 10)
        {
            clcd_putch('_', LINE2(index));
        }
        else
        {
            clcd_putch(' ', LINE2(index));
        }

        if(key == SW4)
        {
            if(index < 4)
            {
                confirm_passwd[index] = '1';

                clcd_putch('*', LINE2(index));

                index++;
            }
        }

        else if(key == SW5)
        {
            if(index < 4)
            {
                confirm_passwd[index] = '0';

                clcd_putch('*', LINE2(index));

                index++;
            }
        }

        if(index == 4)
        {
            confirm_passwd[4] = '\0';

            if(my_strcmp(new_passwd, confirm_passwd) == 0)
            {
                for(int i = 0; i < 5; i++)
                {
                    pass[i] = new_passwd[i];
                }

                save_password();

                clcd_clear();

                clcd_print("PASSWORD", LINE1(0));
                clcd_print("CHANGED", LINE2(0));

                __delay_ms(2000);

                state = 0;
                index = 0;

                return 1;
            }
            else
            {
                clcd_clear();

                clcd_print("PASSWORD", LINE1(0));
                clcd_print("MISMATCH", LINE2(0));

                __delay_ms(2000);

                state = 0;
                index = 0;

                clcd_clear();
            }
        }
    }

    if(key == SW1)
    {
        state = 0;

        index = 0;

        clcd_clear();

        return 2;
    }

    return 0;
}

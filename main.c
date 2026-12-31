/*
 * File:   main.c
 * Author: Divyashree GM
 * DESCRIPTION :  The Car Black Box System is an embedded project developed using the PIC16F877A microcontroller to monitor and record vehicle events 
 *                such as speed, gear status, and time. The system uses RTC for real-time clock management, external EEPROM for permanent event storage,
 *                and a 16x2 LCD for dashboard display. It provides features like event logging, viewing, deleting, downloading logs, and password-protected 
 *                menu access, making it useful for vehicle monitoring and accident analysis applications
 */




/* Keep these lines above main.h, because the headers define FOSC */
#include <xc.h>
#pragma config FOSC = HS    // 20 MHz crystal
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF    // frees RB3, used by SW4

#include "main.h"

extern volatile unsigned char seconds;
extern volatile unsigned char screen_flag;
unsigned char mode;

void init_fun(void)
{
    ADCON1 = 0x8E;      // only AN0 analog, so RE1 and RE2 work for the LCD

    init_digital_keypad();
    init_clcd();
    init_adc();
    init_i2c(100000);
    init_ds1307();
    load_saved_data();
    init_uart(9600);
    init_timer();
}

void main(void)
{
    mode = MODE_DASHBOARD;
    unsigned char key;

    init_fun();

    while(1)
    {
        key = read_digital_keypad(EDGE);

        if(mode != MODE_DASHBOARD)
        {
            if(key != ALL_RELEASED || (mode == MODE_LOGIN && login_is_blocked()))
            {
                seconds = 0;

                screen_flag = 0;
            }

            if(screen_flag)
            {
                clcd_clear();

                seconds = 0;

                screen_flag = 0;

                mode = MODE_DASHBOARD;
            }
        }

        if(mode == MODE_DASHBOARD)
        {
            dashboard(key);

            if(key == SW4)
            {
                clcd_clear();

                reset_login();

                seconds = 0;

                screen_flag = 0;

                mode = MODE_LOGIN;
            }
        }

        else if(mode == MODE_LOGIN)
        {
            unsigned char result;

            result = login(key);

            if(result == 1)
            {
                clcd_clear();

                mode = MODE_MENU;
            }
        }

        else if(mode == MODE_MENU)
        {
            unsigned char res;

            res = menu(key);

            if(res == 10)
            {
                clcd_clear();

                mode = MODE_DASHBOARD;
            }

            else if(res == 1)
            {
                clcd_clear();

                mode = MODE_VIEW_LOG;
            }
            else if(res == 2)
            {
                clcd_clear();
                mode = MODE_DELETE_LOG;
            }
            else if(res == 3)
            {
                clear_log();

                clcd_clear();

                mode = MODE_MENU;
            }

            else if(res == 4)
            {
                download_log();

                clcd_clear();

                clcd_print("CHECK IN", LINE1(3));
                clcd_print("TERA TERM", LINE2(3));

                __delay_ms(1000);

                mode = MODE_MENU;
            }

            else if(res == 5)
            {
                clcd_clear();

                load_dummy_time();

                mode = MODE_SET_TIME;
            }

            else if(res == 6)
            {
                clcd_clear();

                reset_change_password();

                mode = MODE_CHANGE_PASSWORD;
            }
        }

        else if(mode == MODE_VIEW_LOG)
        {
            unsigned char ret;

            ret = view_logs(key);

            if(ret == 1)
            {
                clcd_clear();

                mode = MODE_MENU;
            }
        }

        else if(mode == MODE_SET_TIME)
        {
            unsigned char ret;

            ret = set_time(key);

            if(ret == 1 || ret == 2)
            {
                clcd_clear();

                mode = MODE_MENU;
            }
        }

        else if(mode == MODE_CHANGE_PASSWORD)
        {
            unsigned char ret;

            ret = change_password(key);

            if(ret == 1 || ret == 2)
            {
                clcd_clear();

                mode = MODE_MENU;
            }
        }
        else if(mode == MODE_DELETE_LOG)
        {
            unsigned char ret;

            ret = delete_logs(key);

            if(ret == 1)
            {
                clcd_clear();

                mode = MODE_MENU;
            }
        }
    }
}


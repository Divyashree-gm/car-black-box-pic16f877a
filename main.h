/* 
 * File:   main.h
 * Author: divya
 *
 */

#ifndef MAIN_H
#define	MAIN_H

#include <xc.h>
#include "digital_keypad.h"
#include "clcd.h"
#include "adc.h"
#include "i2c.h"
#include "uart.h"

#define ALL_RELEASED 0x3F

#define MODE_DASHBOARD        0
#define MODE_LOGIN            1
#define MODE_MENU             2
#define MODE_VIEW_LOG         3
#define MODE_DELETE_LOG       4
#define MODE_SET_TIME         5
#define MODE_CHANGE_PASSWORD  6

void __interrupt() isr(void);
void init_timer();

void dashboard(unsigned char key);
unsigned char login(unsigned char key);
void reset_login(void);
unsigned char login_is_blocked(void);
int my_strcmp(char *s1, char *s2);
void display_dashboard(void);

unsigned char menu(unsigned char key);

unsigned char read_external_eeprom(unsigned char addr);
void write_external_eeprom(unsigned char addr, unsigned char data);
void save_log_info(void);
void save_password(void);
void load_saved_data(void);

void clear_log(void);
unsigned char view_logs(unsigned char key);
void display_log(unsigned char event_no);
void read_event(unsigned char event_no, char *log);
void load_dummy_time(void);
unsigned char set_time(unsigned char key);
void download_log(void);
unsigned char change_password(unsigned char key);
void reset_change_password(void);
unsigned char delete_logs(unsigned char key);
void delete_event(unsigned char event_no);



#endif	/* MAIN_H */


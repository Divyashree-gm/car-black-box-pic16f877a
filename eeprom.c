/*
 * File:   eeprom.c
 * Author: divya
 *
 * EEPROM map
 *   0  - 99  : 10 events x 10 bytes
 *   100      : marker, tells that the settings below are valid
 *   101      : event_count
 *   102      : write_index
 *   103      : oldest_index
 *   104 - 107: password
 */


#include "main.h"

#define EEPROM_WRITE 0xA0
#define EEPROM_READ  0xA1

#define MARKER_ADDR    100
#define COUNT_ADDR     101
#define WRITE_ADDR     102
#define OLDEST_ADDR    103
#define PASSWORD_ADDR  104
#define MARKER_VALUE   0xB5

extern unsigned char event_count;
extern unsigned char write_index;
extern unsigned char oldest_index;
extern char pass[5];

void write_external_eeprom(unsigned char addr, unsigned char data)
{
    i2c_start();
    i2c_write(EEPROM_WRITE);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();

    __delay_ms(10);     /* write cycle time, covers slower 24C04 parts */
}

unsigned char read_external_eeprom(unsigned char addr)
{
    unsigned char data;

    i2c_start();
    i2c_write(EEPROM_WRITE);
    i2c_write(addr);

    i2c_rep_start();
    i2c_write(EEPROM_READ);

    data = i2c_read(0);
    i2c_stop();

    return data;
}

void save_log_info(void)
{
    write_external_eeprom(COUNT_ADDR, event_count);
    write_external_eeprom(WRITE_ADDR, write_index);
    write_external_eeprom(OLDEST_ADDR, oldest_index);
}

void save_password(void)
{
    for(unsigned char i = 0; i < 4; i++)
    {
        write_external_eeprom(PASSWORD_ADDR + i, (unsigned char)pass[i]);
    }
}

/* Called once at power up */
void load_saved_data(void)
{
    if(read_external_eeprom(MARKER_ADDR) != MARKER_VALUE)
    {
        /* new EEPROM: store the defaults */
        save_log_info();
        save_password();
        write_external_eeprom(MARKER_ADDR, MARKER_VALUE);
        return;
    }

    event_count = read_external_eeprom(COUNT_ADDR);
    write_index = read_external_eeprom(WRITE_ADDR);
    oldest_index = read_external_eeprom(OLDEST_ADDR);

    if(event_count > 10 || write_index > 9 || oldest_index > 9)
    {
        event_count = 0;
        write_index = 0;
        oldest_index = 0;
    }

    for(unsigned char i = 0; i < 4; i++)
    {
        char c = (char)read_external_eeprom(PASSWORD_ADDR + i);

        if(c == '0' || c == '1')
        {
            pass[i] = c;
        }
    }
}

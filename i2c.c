/*
 * File:   i2c.c
 * I2C master driver using the MSSP module (RC3 = SCL, RC4 = SDA)
 */

#include "main.h"

/* Wait until no start, stop, receive, ACK or transmit is in progress */
static void i2c_wait_for_idle(void)
{
    while((SSPCON2 & 0x1F) || (SSPSTAT & 0x04))
    {
        continue;
    }
}

void init_i2c(unsigned long baud)
{
    /* SCL and SDA must be inputs, the MSSP module drives them */
    TRISC3 = 1;
    TRISC4 = 1;

    SSPSTAT = 0x80;     /* slew rate control off for 100 kHz */
    SSPCON2 = 0x00;
    SSPADD = (unsigned char)((FOSC / (4 * baud)) - 1);
    SSPCON = 0x28;      /* SSPEN = 1, I2C master mode */
}

void i2c_start(void)
{
    i2c_wait_for_idle();
    SEN = 1;
}

void i2c_rep_start(void)
{
    i2c_wait_for_idle();
    RSEN = 1;
}

void i2c_stop(void)
{
    i2c_wait_for_idle();
    PEN = 1;
}

/* ack = 1 to continue reading, ack = 0 for the last byte */
unsigned char i2c_read(unsigned char ack)
{
    unsigned char data;

    i2c_wait_for_idle();
    RCEN = 1;
    i2c_wait_for_idle();
    data = SSPBUF;

    ACKDT = (ack == 0);
    ACKEN = 1;

    return data;
}

/* returns 1 if the slave acknowledged */
int i2c_write(unsigned char data)
{
    i2c_wait_for_idle();
    SSPBUF = data;
    i2c_wait_for_idle();

    return !ACKSTAT;
}

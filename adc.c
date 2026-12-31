
#include "main.h"

void init_adc(void)
{
    /* ADCON1 (right justified, only AN0 analog) is set in init_fun() */
    ADCON0 = 0x81;      /* Fosc/32 = 1.6 us per bit at 20 MHz, ADC on */
}

unsigned short read_adc(unsigned char channel)
{
    ADCON0 = (unsigned char)((ADCON0 & 0xC7) | (channel << 3));
    __delay_us(20);     /* acquisition time */

    GO = 1;

    while(nDONE)
    {
        continue;
    }

    return (unsigned short)(((unsigned short)ADRESH << 8) | ADRESL);
}

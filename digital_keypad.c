
#include "main.h"

void init_digital_keypad(void)
{
    TRISB = TRISB | 0x3F;
}
unsigned char read_digital_keypad(unsigned char trigger_method)
{
    static unsigned char once = 1;
    if(trigger_method == LEVEL)//LEVEL
    {
        return (PORTB & 0x3F);
    }
    else//EDGE
    {
        unsigned char key = PORTB & 0x3F;

        if((key != 0x3F) && once)
        {
            once = 0;
            return key;
        }
        else if(key == 0x3F)
        {
            once = 1;
        }
        return 0x3F;
    }
}
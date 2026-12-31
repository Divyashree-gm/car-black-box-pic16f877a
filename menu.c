
#include "main.h"
unsigned char menu(unsigned char key)
{
    static unsigned char index = 0; 
    static unsigned char top = 0;  

    static const char * const menu[] = {"View log       ","Delete log   ","Clear log      ","Download log   ","Set time       ","Change passwd  "};

    // DOWN
    if(key == SW5)
    {
        if(index < 5)
        {
            index++;
            if(index > top + 1)
                top++;
        }
    }

    // UP
    else if(key == SW4)
    {
        if(index > 0)
        {
            index--;
            if(index < top)
                top--;
        }
    }

    if(index == top)
        clcd_print("* ", LINE1(0));
    else
        clcd_print("  ", LINE1(0));

    clcd_print(menu[top], LINE1(2));

    if(index == top + 1)
        clcd_print("* ", LINE2(0));
    else
        clcd_print("  ", LINE2(0));

    clcd_print(menu[top + 1], LINE2(2));

    if(key == SW6)
        return index + 1;
    
    if(key == SW1)
    {
        return 10;
    }
    
    return 0;
}

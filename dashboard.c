#include "main.h"

const char* const gears[] = {"ON","GN","G1","G2","G3","G4","G5","GR","CL"};
static unsigned char pos = 0,prev_pos = 0;
unsigned short adc_val = 0;
unsigned char clock_reg[3];
char time[9];
unsigned char event_count = 0;
unsigned char write_index = 0;
unsigned char oldest_index = 0;

void store_events(void)
{
    unsigned char addr;

    addr = write_index * 10;

    for(int i = 0; i < 8; i++)
    {
        if(i == 2 || i == 5)
        {
            continue;
        }

        write_external_eeprom(addr++, time[i]);
    }

    write_external_eeprom(addr++, gears[pos][0]);
    write_external_eeprom(addr++, gears[pos][1]);

    write_external_eeprom(addr++, (adc_val / 10) + '0');
    write_external_eeprom(addr++, (adc_val % 10) + '0');

    if(event_count < 10)
    {
        event_count++;
    }
    else
    {
        oldest_index++;

        if(oldest_index >= 10)
        {
            oldest_index = 0;
        }
    }

    write_index++;

    if(write_index >= 10)
    {
        write_index = 0;
    }

    save_log_info();
}

void display_time(unsigned char *clock_reg)
{ 
    // HH ->
    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
    time[1] = (clock_reg[0] & 0x0F) + '0';
    
    time[2] = ':';
    // MM 
    time[3] = ((clock_reg[1] >> 4) & 0x07) + '0';
    time[4] = (clock_reg[1] & 0x0F) + '0';
    
    time[5] = ':';
    // SS
    time[6] = ((clock_reg[2] >> 4) & 0x07) + '0';
    time[7] = (clock_reg[2] & 0x0F) + '0';
    time[8] = '\0';
    
    clcd_print(time, LINE2(2));
}

void get_time(unsigned char *clock_reg)
{
    clock_reg[0] = read_ds1307(HOUR_ADDR) & 0x3F;
    clock_reg[1] = read_ds1307(MIN_ADDR) & 0x7F;
    clock_reg[2] = read_ds1307(SEC_ADDR) & 0x7F;
}

void display_dashboard(void)
{
    clcd_print("TIME ",LINE1(4));
    clcd_print("E ",LINE1(11));
    clcd_print("SP ",LINE1(14));
}
void dashboard(unsigned char key)
{
    display_dashboard();
    
    get_time(clock_reg);
    display_time(clock_reg);
    
    if(key == SW1)
    {
        pos = 8;
    }
    else if(key == SW2)
    {
        if (pos == 8)
        {
            pos = 1;
        }
        else if(pos < 7)
        {
            pos++;
        }
    }
    else if(key == SW3)
    {
        if(pos == 8)
        {
            pos = 1;
        }
        else if(pos > 1) 
             pos--;
    }
    clcd_print(gears[pos],LINE2(11));    
    
    adc_val = (unsigned short)(((unsigned long)read_adc(CHANNEL0) * 99) / 1023);
    
    clcd_putch((adc_val / 10) + '0',LINE2(14));
    clcd_putch((adc_val % 10) + '0',LINE2(15));
    
    if(prev_pos != pos)
    {
        store_events();
        prev_pos = pos;
    }
}

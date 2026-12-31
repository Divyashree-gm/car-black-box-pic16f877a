/* 
 * File:   adc.h
 * Author: divya
 *
 */

#ifndef ADC_H
#define	ADC_H

#define CHANNEL0 0x00  
#define CHANNEL1 0x01 

void init_adc(void);
unsigned short read_adc(unsigned char channel);

#endif	/* ADC_H */


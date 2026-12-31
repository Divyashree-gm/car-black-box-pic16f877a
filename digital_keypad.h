/* 
 * File:   digital_keypad.h
 * Author: divya
 *
 */

#ifndef DIGITAL_KEYPAD_H
#define	DIGITAL_KEYPAD_H

#define LEVEL 0
#define EDGE 1

unsigned char read_digital_keypad(unsigned char trigger_method);
void init_digital_keypad(void);

#define SW1   0x3E
#define SW2   0x3D
#define SW3   0x3B
#define SW4   0x37
#define SW5   0x2F
#define SW6   0x1F

#endif	/* DIGITAL_KEYPAD_H */


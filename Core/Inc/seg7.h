#ifndef SEG7_H
#define SEG7_H

#include <stdint.h>

#define SEG7_COMMON_ANODE 1

/*

--- a ---
f       b
--- g ---
e       c
--- d --- .dp

bit | mask | segment
0   | 0x01 | a
1   | 0x02 | b
2   | 0x04 | c
3   | 0x08 | d
4   | 0x10 | e
5   | 0x20 | f
6   | 0x40 | g
7   | 0x80 | dp

«F» = a + e + f + g = (1u<<0) | (1u<<4) | (1u<<5) | (1u<<6) = 0x01 + 0x10 + 0x20 + 0x40 = 0x71u

*/

#define SEG7_SYM_BLANK 0x00u
#define SEG7_SYM_MINUS 0x40u /* «-» (g) */
#define SEG7_SYM_OPEN 0x5Cu /* «o» (c d e g) */
#define SEG7_SYM_FAIL 0x71u /* «F» (a e f g) */
#define SEG7_SYM_ALARM 0x79u /* «E» (a d e f g) */

extern volatile uint8_t g_seg_pattern;

void Seg7_Init(void);
void Seg7_ShowDigit(uint8_t digit);
void Seg7_ShowPattern(uint8_t pattern);

#endif /* SEG7_H */

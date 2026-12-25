/* text_format_race_time - Writes a time as minutes, seconds and hundredths, ready to be shown. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u8 D_8005BC54[];

void text_format_race_time(s32 arg0, s32 arg1) {
    s32 c, s, m, r;

    c = arg0 % 100;
    m = r = arg0 / 6000;
    r = arg0 - r * 6000;
    s = r / 100;
    sprintf(arg1, D_8005BC54, m, s, c);
}

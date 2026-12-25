/* sys_reset_clock - Makes the hundredths-of-a-second clock used by the menus start again from zero the next time it is read. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8004BC88;

s32 sys_reset_clock(void) {
    D_8004BC88 = 0;
    return 1;
}

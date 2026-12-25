/* menu_get_clock - Tells the time of the current menu step, in hundredths of a second; menu screens note it when they open. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009A808;

s32 menu_get_clock(void) {
    return D_8009A808;
}

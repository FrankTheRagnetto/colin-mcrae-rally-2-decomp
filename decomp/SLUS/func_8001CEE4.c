/* race_is_catch_up_help_on - Tells whether the option that helps the car behind is on in two-player races. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_8004C668;

s32 race_is_catch_up_help_on(void) {
    return ((u32) D_8004C668 >> 9) & 1;
}

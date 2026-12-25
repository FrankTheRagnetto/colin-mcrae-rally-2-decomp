/* race_is_time_limit_reached - Tells whether the race clock ran out of time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800DA3FC;

u8 race_is_time_limit_reached(void) {
    return D_800DA3FC;
}

/* race_get_knockout_computer_level - Tells how the challenge uses computer drivers: zero for none, otherwise how good they are, from novice to expert. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_8004C660;

s32 race_get_knockout_computer_level(void) {
    return ((u32) D_8004C660 >> 0x14) & 7;
}

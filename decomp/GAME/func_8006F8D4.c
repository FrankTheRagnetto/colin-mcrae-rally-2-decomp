/* race_get_split_time - Tells a player's time at a given timing point. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA38C[];

s32 race_get_split_time(s32 arg0, s32 arg1) {
    s32 *p = D_800DA38C;

    return *(s32 *)((arg0 * 9 + arg1) * 4 + (u32)p);
}

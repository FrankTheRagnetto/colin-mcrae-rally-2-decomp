/* race_is_duel_decided - Tells whether a two-driver race has been won early, by the time gap or by laps led. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E9C2F;

u8 race_is_duel_decided(void) {
    return D_800E9C2F;
}

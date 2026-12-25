/* race_is_duel_rule_on - Tells whether the race uses one of the special two-driver winning rules (laps, time gap or laps led). (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_800504C8;

s32 race_is_duel_rule_on(void) {
    return ((u32) D_800504C8 >> 0xB) & 1;
}

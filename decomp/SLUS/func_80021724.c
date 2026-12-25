/* race_get_duel_rule - Tells which winning rule a two-driver race uses: 0 set number of laps, 1 opening a set time gap, 2 leading a set number of laps. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800504C8;

s32 race_get_duel_rule(void) {
    return D_800504C8 & 7;
}

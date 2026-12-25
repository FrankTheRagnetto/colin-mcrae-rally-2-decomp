/* race_get_duel_gap_leader - Tells which driver crossed the line first and so started the time gap in a two-driver race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800E9C30;

s8 race_get_duel_gap_leader(void) {
    return D_800E9C30;
}

/* race_get_duel_gap_time - Gives the time, in hundredths, since the leading driver crossed the line, for the two-driver race won by a time gap. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s16 D_800E9C2A;

s16 race_get_duel_gap_time(void) {
    return D_800E9C2A;
}

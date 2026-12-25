/* race_is_knockout_rerun - Tells whether a restart in the challenge concerns only the current duel, not the whole knockout. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D7251;

u8 race_is_knockout_rerun(void) {
    return D_800D7251;
}

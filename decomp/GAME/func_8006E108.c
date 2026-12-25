/* race_rearm_finale_replay - Lets the closing scene of a championship start its replay again the next time the end screen is shown. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6BC4;

void race_rearm_finale_replay(void) {
    D_800D6BC4 = 0;
}

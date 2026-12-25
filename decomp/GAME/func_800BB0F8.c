/* race_set_knockout_rerun - Marks that a restart in the challenge concerns only the current duel, not the whole knockout. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D7251;

void race_set_knockout_rerun(void) {
    D_800D7251 = 1;
}

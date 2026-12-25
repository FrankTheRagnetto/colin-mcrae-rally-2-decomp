/* race_mark_not_set_up - Marks the race as not set up, so its phases are built from scratch the next time it runs. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6BF0;

void race_mark_not_set_up(void) {
    D_800D6BF0 = 0;
}

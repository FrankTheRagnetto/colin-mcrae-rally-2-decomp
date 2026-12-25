/* race_get_arcade_race - Tells which of the three races inside the arcade group is being played, counting from 0. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800504C4;

s32 race_get_arcade_race(void) {
    return D_800504C4 & 3;
}

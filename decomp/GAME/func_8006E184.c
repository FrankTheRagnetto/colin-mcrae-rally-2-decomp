/* race_get_collision_loser - In a two-car special stage, tells which player lost because the two cars touched, or minus one if nobody did. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6BC6;

s8 race_get_collision_loser(void) {
    return D_800D6BC6;
}

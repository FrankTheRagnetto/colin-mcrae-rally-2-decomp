/* race_get_timing_point_count - Tells how many timing points the stage has, counting the start. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E253C;

s32 race_get_timing_point_count(void) {
    return D_800E253C;
}

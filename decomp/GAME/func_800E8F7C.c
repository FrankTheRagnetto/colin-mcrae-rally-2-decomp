/* race_get_finisher_count - Tells how many cars have finished so far. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800E9356;

s8 race_get_finisher_count(void) {
    return D_800E9356;
}

/* race_is_super_special_stage - Tells whether this is the special stage at the end of a rally, where two cars run together. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_800504C4;

s32 race_is_super_special_stage(void) {
    return ((u32) D_800504C4 >> 0xD) & 1;
}

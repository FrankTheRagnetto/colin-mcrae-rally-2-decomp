/* gfx_is_split_stacked - Says whether the two-player split screen puts the views one above the other instead of side by side. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_8004C660;

s32 gfx_is_split_stacked(void) {
    return ((u32) D_8004C660 >> 0x12) & 1;
}

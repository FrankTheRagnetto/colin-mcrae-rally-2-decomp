/* gfx_get_capped_direct_light - Gives the direct light strength that still fits under full brightness once the background light is counted; flat pictures such as smoke are dimmed by it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B32C;

s32 gfx_get_capped_direct_light(void) {
    return D_8004B32C;
}

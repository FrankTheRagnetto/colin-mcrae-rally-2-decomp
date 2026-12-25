/* gfx_get_start_rain_amount - Tells how heavily it rains or snows at the start of the stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E3CD0;

s32 gfx_get_start_rain_amount(void) {
    return D_800E3CD0;
}

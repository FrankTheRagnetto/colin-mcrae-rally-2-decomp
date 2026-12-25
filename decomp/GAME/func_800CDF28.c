/* trk_is_loop_stage - Tells whether the stage is a loop driven in laps rather than a road from one place to another. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E2BA8;

u8 trk_is_loop_stage(void) {
    return D_800E2BA8;
}

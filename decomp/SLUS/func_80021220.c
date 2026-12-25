/* race_has_opponents_on_track - Tells whether other cars drive on the track at the same time: arcade rivals, or the opponent of a head-to-head special stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_800504C4;

s32 race_has_opponents_on_track(void) {
    return ((u32) D_800504C4 >> 0xA) & 1;
}

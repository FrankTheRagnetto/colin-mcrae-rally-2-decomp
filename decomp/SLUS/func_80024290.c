/* race_get_rally_driver_at_place - Tells which competitor holds a given place in the overall rally table. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800506C0[];

s8 race_get_rally_driver_at_place(s32 arg0) {
    return *(arg0 + D_800506C0);
}

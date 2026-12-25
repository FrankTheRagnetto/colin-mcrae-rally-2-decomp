/* race_get_split_number - Tells how many timing points a car has passed so far (on circuits, within the current lap), so its time can be filed under the right one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2480;

s16 race_get_split_number(s32 arg0) {
    return ((union { u8 s[28]; struct { u8 p[20]; s16 f; } x; } *)&D_800E2480)[arg0].x.f;
}

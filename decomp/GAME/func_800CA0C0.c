/* race_get_net_progress - Tells how far along the route a car is, going back down if it drives backwards; used to rank cars and to help the one behind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2480;

s16 race_get_net_progress(s32 arg0) {
    return ((union { u8 s[28]; struct { u8 p[18]; s16 f; } x; } *)&D_800E2480)[arg0].x.f;
}

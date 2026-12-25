/* race_has_car_changed_point - Tells whether a car has moved to another point of the route on this tick, a quick first check before looking at laps and splits. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2480;

u8 race_has_car_changed_point(s32 arg0) {
    return ((union { u8 s[28]; struct { u8 p[22]; u8 f; } x; } *)&D_800E2480)[arg0].x.f;
}

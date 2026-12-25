/* race_get_best_progress - Tells the furthest a car has got along the route, ignoring any driving backwards. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2480;

u16 race_get_best_progress(s32 arg0) {
    return ((union { u8 s[28]; struct { u8 p[16]; u16 f; } x; } *)&D_800E2480)[arg0].x.f;
}

/* race_get_arcade_points - Tells how many points a driver has in the arcade championship. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80050720;

s16 race_get_arcade_points(s32 arg0) {
    return ((union { u8 s[4]; struct { u8 p[2]; s16 f; } x; } *)&D_80050720)[arg0].x.f;
}

/* trk_get_car_route_section_fraction - Tells how far a car is between two points of the route, from 0 to 1; used to change the weather smoothly along the road. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2C00;

s32 trk_get_car_route_section_fraction(void *arg0) {
    return ((union { u8 s[24]; struct { u8 p[16]; s32 f; } x; } *)&D_800E2C00)[M2C_FIELD(arg0, s8 *, 0xABA)].x.f;
}

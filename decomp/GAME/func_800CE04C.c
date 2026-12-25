/* trk_get_route_direction - Gives the direction the road runs at a chosen point of the route. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void trk_get_route_direction(s32 arg0, M2C_UNK arg1) {
    trk_compute_route_direction(arg1, arg0);
}

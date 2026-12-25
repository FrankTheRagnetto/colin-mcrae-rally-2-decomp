/* trk_get_total_route_points - Tells how many points the whole route of the stage has, including the stretch after the finish. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E2BB0;

s32 trk_get_total_route_points(void) {
    return D_800E2BB0;
}

/* trk_get_route_point_count - Tells how many route points the stage has from its start up to the finish; zero means no route. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E2BAC;

s32 trk_get_route_point_count(void) {
    return D_800E2BAC;
}

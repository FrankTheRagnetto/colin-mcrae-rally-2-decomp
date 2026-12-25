/* trk_get_ground_surface - Turns the ground code stored in the track into the surface type used for grip. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D7FE4[];

u8 trk_get_ground_surface(s16 arg0) {
    return D_800D7FE4[arg0];
}

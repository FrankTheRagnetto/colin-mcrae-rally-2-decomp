/* car_set_physics_rate - Sets the length of one physics step from the number of ticks per second, so the cars move at the same speed whatever the rate. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6EC0;
extern s32 D_800D6EC4;

void car_set_physics_rate(s32 arg0) {
    s32 temp_v0;

    temp_v0 = math_mul_fixed(0xA3D, arg0);
    D_800D6EC4 = temp_v0;
    if (temp_v0 <= 0x9998) {
        D_800D6EC4 = 0x9999;
    }
    D_800D6EC0 = math_reciprocal_fixed(D_800D6EC4);
}

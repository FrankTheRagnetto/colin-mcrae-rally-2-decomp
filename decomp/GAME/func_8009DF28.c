/* car_limit_collision_spin - Caps how much spin a collision can give a car around each of its three axes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6EC4;

void car_limit_collision_spin(void *arg0) {
    if (math_mul_fixed(0x80000, D_800D6EC4) < M2C_FIELD(arg0, s32 *, 0)) {
        M2C_FIELD(arg0, s32 *, 0) = math_mul_fixed(0x80000, D_800D6EC4);
    } else if (M2C_FIELD(arg0, s32 *, 0) < -math_mul_fixed(0x80000, D_800D6EC4)) {
        M2C_FIELD(arg0, s32 *, 0) = (s32) -math_mul_fixed(0x80000, D_800D6EC4);
    }
    if (math_mul_fixed(0x40000, D_800D6EC4) < M2C_FIELD(arg0, s32 *, 4)) {
        M2C_FIELD(arg0, s32 *, 4) = math_mul_fixed(0x40000, D_800D6EC4);
    } else if (M2C_FIELD(arg0, s32 *, 4) < -math_mul_fixed(0x40000, D_800D6EC4)) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) -math_mul_fixed(0x40000, D_800D6EC4);
    }
    if (math_mul_fixed(0x80000, D_800D6EC4) < M2C_FIELD(arg0, s32 *, 8)) {
        M2C_FIELD(arg0, s32 *, 8) = math_mul_fixed(0x80000, D_800D6EC4);
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 8) < -math_mul_fixed(0x80000, D_800D6EC4)) {
        M2C_FIELD(arg0, s32 *, 8) = (s32) -math_mul_fixed(0x80000, D_800D6EC4);
    }
}

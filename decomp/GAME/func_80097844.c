/* car_unpack_impact - Turns a stored knock back into full numbers: where it hit, in which direction and how hard. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800DB5F4[];

void car_unpack_impact(void *arg0) {
    s32 temp_a0_3;
    void *temp_a0;
    void *temp_a0_2;

    M2C_FIELD(D_800DB5F4, s32 *, 0) = (s32) (M2C_FIELD(arg0, s8 *, 9) << 0x10);
    M2C_FIELD(D_800DB5F4, s32 *, 4) = (s32) (M2C_FIELD(arg0, s8 *, 0xA) << 0x10);
    M2C_FIELD(D_800DB5F4, s32 *, 8) = (s32) (M2C_FIELD(arg0, s8 *, 0xB) << 0x10);
    math_scale_vector(D_800DB5F4, D_800DB5F4, math_mul_fixed(0xA0000, math_reciprocal_fixed(0x7F0000)));
    temp_a0 = D_800DB5F4 + 0xC;
    M2C_FIELD(D_800DB5F4, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s8 *, 3) << 0x10);
    M2C_FIELD(D_800DB5F4, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s8 *, 4) << 0x10);
    M2C_FIELD(D_800DB5F4, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s8 *, 5) << 0x10);
    math_divide_vector(temp_a0, temp_a0, 0x7F0000);
    temp_a0_2 = D_800DB5F4 + 0x18;
    M2C_FIELD(D_800DB5F4, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s8 *, 6) << 0x10);
    M2C_FIELD(D_800DB5F4, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s8 *, 7) << 0x10);
    M2C_FIELD(D_800DB5F4, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s8 *, 8) << 0x10);
    math_divide_vector(temp_a0_2, temp_a0_2, 0x7F0000);
    temp_a0_3 = M2C_FIELD(arg0, u8 *, 0) << 0x10;
    M2C_FIELD(D_800DB5F4, s32 *, 0x28) = temp_a0_3;
    M2C_FIELD(D_800DB5F4, s32 *, 0x28) = math_div_fixed(temp_a0_3, 0xFF0000);
    M2C_FIELD(D_800DB5F4, u8 *, 0x2C) = (u8) M2C_FIELD(arg0, u8 *, 1);
    if (M2C_FIELD(arg0, u8 *, 1) == 1) {
        M2C_FIELD(D_800DB5F4, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, u8 *, 2) << 0x10);
        M2C_FIELD(D_800DB5F4, s32 *, 0x24) = math_mul_fixed(M2C_FIELD(D_800DB5F4, s32 *, 0x24), math_mul_fixed(0xA0000, math_reciprocal_fixed(0xFF0000)));
    }
}

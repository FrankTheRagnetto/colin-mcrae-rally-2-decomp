/* math_invert_matrix - Works out the exact opposite of a position-and-rotation, for example to go from the world to the camera's point of view; if there is no opposite it gives the neutral one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void math_invert_matrix(void *arg0, void *arg1) {
    s32 v[4];
    s32 w[4];
    s32 sp30, sp34, sp38, sp3C;
    s32 temp_a0;
    s32 temp_fp;
    s32 temp_s0;
    s32 temp_s0_10;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s0_6;
    s32 temp_s0_7;
    s32 temp_s0_8;
    s32 temp_s0_9;
    s32 temp_s1;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_s7;
    s32 temp_v0;

    temp_s0 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 0x10), M2C_FIELD(arg1, s32 *, 0x20));
    temp_fp = temp_s0 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 0x14), M2C_FIELD(arg1, s32 *, 0x1C));
    temp_s0_2 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, s32 *, 0x1C));
    sp30 = temp_s0_2 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 0x20));
    temp_s0_3 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 0x14));
    sp34 = temp_s0_3 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, s32 *, 0x10));
    temp_s0_4 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 0x14), M2C_FIELD(arg1, s32 *, 0x18));
    temp_s5 = temp_s0_4 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 0xC), M2C_FIELD(arg1, s32 *, 0x20));
    temp_s0_5 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 0x20));
    sp38 = temp_s0_5 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, s32 *, 0x18));
    temp_s0_6 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, s32 *, 0xC));
    sp3C = temp_s0_6 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 0x14));
    temp_s0_7 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 0xC), M2C_FIELD(arg1, s32 *, 0x1C));
    temp_s4 = temp_s0_7 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 0x10), M2C_FIELD(arg1, s32 *, 0x18));
    temp_s0_8 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 0x18));
    temp_s6 = temp_s0_8 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 0x1C));
    temp_s0_9 = math_mul_fixed(M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 0x10));
    temp_s7 = temp_s0_9 - math_mul_fixed(M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 0xC));
    temp_s0_10 = math_mul_fixed(temp_fp, M2C_FIELD(arg1, s32 *, 0));
    temp_s1 = math_mul_fixed(temp_s5, M2C_FIELD(arg1, s32 *, 4));
    temp_a0 = temp_s0_10 + temp_s1 + math_mul_fixed(temp_s4, M2C_FIELD(arg1, s32 *, 8));
    if (temp_a0 == 0) {
        math_set_identity_transform(arg0);
        return;
    }
    temp_v0 = math_reciprocal_fixed(temp_a0);
    M2C_FIELD(arg0, s32 *, 0) = math_mul_fixed(temp_v0, temp_fp);
    M2C_FIELD(arg0, s32 *, 0xC) = math_mul_fixed(temp_v0, temp_s5);
    M2C_FIELD(arg0, s32 *, 0x18) = math_mul_fixed(temp_v0, temp_s4);
    M2C_FIELD(arg0, s32 *, 4) = math_mul_fixed(temp_v0, sp30);
    M2C_FIELD(arg0, s32 *, 0x10) = math_mul_fixed(temp_v0, sp38);
    M2C_FIELD(arg0, s32 *, 0x1C) = math_mul_fixed(temp_v0, temp_s6);
    M2C_FIELD(arg0, s32 *, 8) = math_mul_fixed(temp_v0, sp34);
    M2C_FIELD(arg0, s32 *, 0x14) = math_mul_fixed(temp_v0, sp3C);
    M2C_FIELD(arg0, s32 *, 0x20) = math_mul_fixed(temp_v0, temp_s7);
    v[0] = -M2C_FIELD(arg1, s32 *, 0x24);
    v[1] = -M2C_FIELD(arg1, s32 *, 0x28);
    v[2] = -M2C_FIELD(arg1, s32 *, 0x2C);
    math_rotate_vector(w, v, arg0);
    M2C_FIELD(arg0, s32 *, 0x24) = w[0];
    M2C_FIELD(arg0, s32 *, 0x28) = w[1];
    M2C_FIELD(arg0, s32 *, 0x2C) = w[2];
}

/* car_apply_steering - Turns the car's nose the way the front wheels point, more at higher speed but never faster than a fixed limit, pushes the front sideways, and slows the car when the ground suddenly gets steeper. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct {
    u8 p0[0x1B5]; u8 f1B5; u8 p1[0x31C - 0x1B6];
    V3 f31C, f328, f334; u8 p2[0x3C4 - 0x340];
    V3 f3C4; u8 p3[0x3E0 - 0x3D0];
    s32 f3E0; u8 p4[0x448 - 0x3E4];
    V3 f448, f454; u8 p5[0x604 - 0x460];
    V3 f604, f610; u8 p6[0x6F0 - 0x61C];
    s32 f6F0; u8 p7[0x72C - 0x6F4];
    s32 f72C; u8 p8[0x7D0 - 0x730];
    s32 f7D0; u8 p9[0x96C - 0x7D4];
    s32 f96C; u8 pA[0xAB0 - 0x970];
    s16 fAB0; u8 pB[0xAC8 - 0xAB2];
    u8 fAC8; u8 pC[0xAF6 - 0xAC9];
    u8 fAF6;
} Glb;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern Glb *D_800DB1CC;
#define G D_800DB1CC

void car_apply_steering(void) {
    V3 a, b, c;
    s32 lim, lo, v, v2, v3, n;

    if (G->fAC8 != 0 && G->fAF6 != 0) {
        lim = math_mul_fixed(0x624, D_800D6EC0);
        lo = math_mul_fixed(0x312, D_800D6EC0);
        v = math_mul_fixed(G->f3E0, 0x03E80000);
        G->f3E0 = math_mul_fixed(v - math_mul_fixed(v, lim), 0x41);
        if (__builtin_abs(G->f72C) < 0x28F) {
            a.x = 0;
            a.y = 0;
            a.z = 0;
        } else {
            a.x = D_80013140[(G->fAB0 + 0x400) & 0xFFF] * 4;
            a.y = 0;
            a.z = -(D_80013140[G->fAB0 & 0xFFF] * 4);
        }
        math_rotate_vector(&b, &a, G->f6F0);
        if (math_dot_product(&G->f3C4, &G->f31C) >= 0) {
            math_scale_vector(&b, &b, math_mul_fixed(G->f72C, 0x2604));
        } else {
            math_scale_vector(&b, &b, -math_mul_fixed(G->f72C, 0x2604));
        }
        a.x = G->f31C.x + b.x;
        a.y = G->f31C.y + b.y;
        a.z = G->f31C.z + b.z;
        math_divide_vector(&a, &a, math_vector_length(&a));
        c.x = a.x - G->f31C.x;
        c.y = a.y - G->f31C.y;
        c.z = a.z - G->f31C.z;
        n = math_vector_length(&c);
        if (n < lo) {
            G->f31C = a;
        } else {
            math_divide_vector(&a, &c, n);
            math_scale_vector(&a, &a, lo);
            a.x = G->f31C.x + a.x;
            a.y = G->f31C.y + a.y;
            a.z = G->f31C.z + a.z;
            math_divide_vector(&G->f31C, &a, math_vector_length(&a));
        }
        math_scale_vector(&a, &G->f31C, math_dot_product(&G->f31C, &G->f334));
        a.x = G->f334.x - a.x;
        a.y = G->f334.y - a.y;
        a.z = G->f334.z - a.z;
        math_divide_vector(&G->f334, &a, math_vector_length(&a));
        math_cross_product(&a, &G->f334, &G->f31C);
        math_divide_vector(&G->f328, &a, math_vector_length(&a));
        math_scale_vector(&a, &G->f328, math_dot_product(&G->f3C4, &G->f328));
        a.x = G->f3C4.x - a.x;
        a.y = G->f3C4.y - a.y;
        a.z = G->f3C4.z - a.z;
        if (math_vector_length(&a) > 0) {
            v2 = math_mul_fixed(math_mul_fixed(0x1E0000, G->f72C), G->f7D0);
            if (G->f1B5 != 0) {
                v2 += math_mul_fixed(v2, 0x20000);
            }
            math_scale_vector(&a, &G->f334, v2);
            G->f604.x += a.x;
            G->f604.y += a.y;
            G->f604.z += a.z;
            G->f610.x += a.x;
            G->f610.y += a.y;
            G->f610.z += a.z;
        }
        a = G->f3C4;
        a.y = 0;
        n = math_vector_length(&a);
        if (n > 0) {
            math_divide_vector(&a, &a, n);
            v3 = math_dot_product(&a, &G->f448);
            n = math_dot_product(&a, &G->f454) - v3;
            if (n >= 0x42) {
                n = math_mul_fixed(n, G->f96C);
                if (n > 0x10000) {
                    n = 0x10000;
                }
                math_scale_vector(&G->f3C4, &G->f3C4, 0x10000 - n);
            }
        }
    }
}

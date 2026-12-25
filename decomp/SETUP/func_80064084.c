/* car_unpack_stored_knock - Turns one remembered knock, kept in 13 small numbers, back into full values: where it hit, in which direction, how hard, what kind and how wide. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { V3 a, b, c; s32 d, e; u8 on; } S;
typedef struct { u8 e, on, d; s8 bx, by, bz, cx, cy, cz, ax, ay, az; } P;
extern S D_8007A0E4;

void car_unpack_stored_knock(P *arg0) {
    D_8007A0E4.a.x = arg0->ax << 16;
    D_8007A0E4.a.y = arg0->ay << 16;
    D_8007A0E4.a.z = arg0->az << 16;
    math_scale_vector(&D_8007A0E4.a, &D_8007A0E4.a, math_mul_fixed(0xA0000, math_reciprocal_fixed(0x7F0000)));
    D_8007A0E4.b.x = arg0->bx << 16;
    D_8007A0E4.b.y = arg0->by << 16;
    D_8007A0E4.b.z = arg0->bz << 16;
    math_divide_vector(&D_8007A0E4.b, &D_8007A0E4.b, 0x7F0000);
    D_8007A0E4.c.x = arg0->cx << 16;
    D_8007A0E4.c.y = arg0->cy << 16;
    D_8007A0E4.c.z = arg0->cz << 16;
    math_divide_vector(&D_8007A0E4.c, &D_8007A0E4.c, 0x7F0000);
    D_8007A0E4.e = arg0->e << 16;
    D_8007A0E4.e = math_div_fixed(D_8007A0E4.e, 0xFF0000);
    D_8007A0E4.on = arg0->on;
    if (arg0->on == 1) {
        D_8007A0E4.d = arg0->d << 16;
        D_8007A0E4.d = math_mul_fixed(D_8007A0E4.d, math_mul_fixed(0xA0000, math_reciprocal_fixed(0xFF0000)));
    }
}

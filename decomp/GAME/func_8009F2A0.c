/* trk_get_height_on_triangle - Works out the exact ground height at a point on one triangle, plus its slope and its surface type. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V4;
extern s8 *D_800DE42C;

s32 trk_get_height_on_triangle(V3 *arg0, s16 arg1, s32 arg2, V3 *arg3, s16 *arg4) {
    V3 p[3];
    V4 a;
    V4 b;
    s32 d;
    s32 t;

    if (!(trk_get_ground_triangle(p, arg1) & 0xFF)) {
        return 0;
    }
    *arg4 = D_800DE42C[arg1];
    a.x = p[1].x - p[0].x;
    a.y = p[1].y - p[0].y;
    a.z = p[1].z - p[0].z;
    b.x = p[2].x - p[0].x;
    b.y = p[2].y - p[0].y;
    b.z = p[2].z - p[0].z;
    math_divide_vector(&a, &a, math_vector_length(&a));
    math_divide_vector(&b, &b, math_vector_length(&b));
    math_cross_product(arg3, &a, &b);
    math_divide_vector(arg3, arg3, math_vector_length(arg3));
    d = math_dot_product(p, arg3);
    if (arg3->y != 0) {
        t = math_mul_fixed(arg0->x, arg3->x);
        return math_div_fixed((d - t) - math_mul_fixed(arg0->z, arg3->z), arg3->y);
    }
    return arg2;
}

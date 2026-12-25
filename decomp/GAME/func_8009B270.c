/* car_push_boxes_apart - Moves two overlapping collision boxes apart, sharing the movement between them in a given proportion. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 p0[0x2C]; V3 f2C[4]; u8 p1[0x30]; V3 *f8C; V3 *f90; } Box;
typedef struct { u8 p[0x2C]; V3 v; } Off;
extern V3 D_800DBBC0;
extern V3 D_800DBBCC;
extern V3 D_800DD41C;

void car_push_boxes_apart(Box *arg0, Box *arg1, V3 *arg2, s32 arg3, s32 arg4) {
    V3 d;
    s32 i, t;

    D_800DD41C = *arg2;
    if (arg3 > 0) {
        t = math_mul_fixed(arg3, arg4);
        arg3 -= t;
        if (arg4 != 0) {
            math_scale_vector(&d, arg2, t);
            D_800DBBCC.x += d.x;
            D_800DBBCC.y += d.y;
            D_800DBBCC.z += d.z;
            arg1->f90->x += d.x;
            arg1->f90->y += d.y;
            arg1->f90->z += d.z;
            for (i = 0; i < 8; i++) {
                arg1->f8C[i].x += d.x;
                arg1->f8C[i].y += d.y;
                arg1->f8C[i].z += d.z;
            }
            for (i = 0; i < 4; i++) {
                V3 *p = &((Off *)((V3 *)arg1 + i))->v;
 p->x += d.x;
 p->y += d.y;
 p->z += d.z;
            }
        }
        if (arg4 != 0x10000) {
            math_scale_vector(&d, arg2, -arg3);
            D_800DBBC0.x += d.x;
            D_800DBBC0.y += d.y;
            D_800DBBC0.z += d.z;
            arg0->f90->x += d.x;
            arg0->f90->y += d.y;
            arg0->f90->z += d.z;
            for (i = 0; i < 8; i++) {
                arg0->f8C[i].x += d.x;
                arg0->f8C[i].y += d.y;
                arg0->f8C[i].z += d.z;
            }
            for (i = 0; i < 4; i++) {
                V3 *p = &((Off *)((V3 *)arg0 + i))->v;
 p->x += d.x;
 p->y += d.y;
 p->z += d.z;
            }
        }
    }
}

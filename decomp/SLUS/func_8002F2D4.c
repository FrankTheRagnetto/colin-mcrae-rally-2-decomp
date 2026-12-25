/* gfx_draw_glow_on_ground - Draws the pool of light a lamp throws on the ground beneath it, weaker the higher the lamp is. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { V3 p; Col c; s32 f10, f14; } Vtx;
typedef struct {
    s32 id; V3 f4; V3 f10; V3 f1C; V3 f28; s32 f34, f38, f3C, f40, f44, f48, f4C; u8 f50, f51;
} Obj;
extern Vtx D_80049D78[];

void gfx_draw_glow_on_ground(Obj *o, V3 *arg1) {
    V3 p, a, b, t;
    Col c;
    s32 d, k, i;

    p.x = (*arg1).x - o->f1C.x;
    p.y = (*arg1).y - o->f1C.y;
    p.z = (*arg1).z - o->f1C.z;
    d = math_dot_product(&p, &o->f28);
    math_scale_vector(&p, &o->f28, d);
    p.x = (*arg1).x - p.x;
    p.y = (*arg1).y - p.y;
    p.z = (*arg1).z - p.z;
    k = d;
    if (k < 0) {
        k = -k;
    }
    k = math_mul_fixed(k - 0x6666, 0x1AAAC);
    if (k > 0x10000) {
        k = 0x10000;
    } else if (k < 0) {
        k = 0;
    }
    k = 0x10000 - k;
    a.x = 0x10000;
    a.y = 0;
    a.z = 0;
    math_scale_vector(&t, &o->f28, math_dot_product(&a, &o->f28));
    a.x = a.x - t.x;
    a.y = a.y - t.y;
    a.z = a.z - t.z;
    math_divide_vector(&a, &a, math_vector_length(&a));
    math_cross_product(&b, &a, &o->f28);
    math_divide_vector(&b, &b, math_vector_length(&b));
    math_scale_vector(&a, &a, math_mul_fixed(o->f40, o->f34));
    math_scale_vector(&b, &b, math_mul_fixed(o->f40, o->f34));
    {
    V3 *q0 = &D_80049D78[0].p;
    V3 *q1 = &D_80049D78[1].p;
    V3 *q2 = &D_80049D78[2].p;
    V3 *q3 = &D_80049D78[3].p;
    q0->x = p.x + a.x;
    q0->y = p.y + a.y;
    q0->z = p.z + a.z;
    q2->x = p.x - a.x;
    q2->y = p.y - a.y;
    q2->z = p.z - a.z;
    q1->x = q0->x + b.x;
    q1->y = q0->y + b.y;
    q1->z = q0->z + b.z;
    q0->x = q0->x - b.x;
    q0->y = q0->y - b.y;
    q0->z = q0->z - b.z;
    q3->x = q2->x - b.x;
    q3->y = q2->y - b.y;
    q3->z = q2->z - b.z;
    q2->x = q2->x + b.x;
    q2->y = q2->y + b.y;
    q2->z = q2->z + b.z;
    }
    k = math_mul_fixed(k, o->f3C) * o->f51;
    c.a = 1;
    c.r = k >> 16;
    c.g = k >> 16;
    c.b = k >> 16;
    for (i = 0; i < 4; i++) {
        D_80049D78[i].c = c;
    }
    gfx_queue_vertex_triangle(0, &D_80049D78[0], &D_80049D78[1], &D_80049D78[2], o->f48, 0xE);
    gfx_queue_vertex_triangle(0, &D_80049D78[0], &D_80049D78[2], &D_80049D78[3], o->f48, 0xE);
}

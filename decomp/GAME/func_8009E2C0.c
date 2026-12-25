/* trk_measure_object_box - While a stage loads, measures a piece of scenery (its direction, height and half sizes) so that cars can bump into it as a box. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s16 x, z, top, bot, a, b; } S;
typedef struct { s32 p; S *s; } O;
s32 math_vector_length(V *);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);

static __inline__ void set(V *v, s32 x, s32 y, s32 z) { v->x = x; v->y = y; v->z = z; }
static __inline__ void perp(V *v, V *w) { v->x = w->z; v->y = 0; v->z = -w->x; }
void trk_measure_object_box(V *arg0, V *arg1, O *arg2) {
    V p;
    V d;
    V e;
    s32 i, a, b, m, n;
    S *s = arg2->s;

    n = 0;
    m = 0;
    s->bot = 0;
    s->top = 0;
    if (__builtin_abs(arg0[0].y) > 0xFD70) {
        d = arg0[1];
        d.y = 0;
        math_divide_vector(&d, &d, math_vector_length(&d));
    } else {
        d = arg0[0];
        d.y = 0;
        math_divide_vector(&d, &d, math_vector_length(&d));
    }
do {    e.x = d.z;
    e.y = 0;
    e.z = -d.x;
} while (0);    for (i = 0; i < 8; i++) {
        p.x = arg1[i].x;
        p.y = arg1[i].y;
        p.z = arg1[i].z;
        a = math_dot_product(&p, &d);
        b = math_dot_product(&p, &e);
        if (a > 0 && a > m) {
            m = a;
        }
        if (b > 0 && b > n) {
            n = b;
        }
        if (p.y > s->top << 9) {
            s->top = p.y >> 9;
        }
        if (p.y < s->bot << 9) {
            s->bot = p.y >> 9;
        }
    }
    s->x = d.x >> 9;
    s->z = d.z >> 9;
    s->a = m >> 9;
    s->b = n >> 9;
}

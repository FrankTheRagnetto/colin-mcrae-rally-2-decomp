/* gfx_queue_world_triangle - Adds one loose triangle, such as a spark, a paint chip or a car's shadow, to the list drawn at the end of the view. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, z, w; } SV;
typedef struct {
    SV v[3];
    u8 r, g; u16 b : 8; u16 on : 1; u16 lay : 7;
    u8 u0, v0; u16 clut;
    u8 u1, v1; u16 tpage;
    u8 u2, v2; u8 tex; u8 f27;
} Tri;
typedef struct { u16 f0, clut, f4, tpage, f8, fA, x; u8 y, fF; u8 pad[0x14]; u16 mode; } Tex;
typedef struct { Tex *tex; u8 r, g, b, a; s32 f8, fC; u8 uv[6]; } Mat;
extern s16 D_80049D70;
extern u8 D_80049D72;
extern u8 D_80049D74;
extern Tri D_80056ED8[];

void gfx_queue_world_triangle(s32 *arg0, s32 *arg1, s32 *arg2, Mat *arg3) {
    Tri *t;
    Tex *x;
    s32 mode, u, m, z;

    if (D_80049D70 < 0x64) {
        t = &D_80056ED8[D_80049D70];
        t->v[0].x = arg0[0] / 2048;
        t->v[0].y = arg0[1] / 2048;
        t->v[0].z = arg0[2] / 2048;
        t->v[1].x = arg1[0] / 2048;
        t->v[1].y = arg1[1] / 2048;
        t->v[1].z = arg1[2] / 2048;
        t->v[2].x = arg2[0] / 2048;
        t->v[2].y = arg2[1] / 2048;
        t->v[2].z = arg2[2] / 2048;
        t->r = arg3->r;
        t->g = arg3->g;
        t->b = arg3->b;
        t->on = arg3->a != 0xFF;
        x = arg3->tex;
        if (x != NULL) {
mode = x->mode; t->clut = x->clut; do { m = 2; } while (0); t->tpage = x->tpage; m -= mode; u = x->x; u &= 0x3F; u <<= m; z = arg3->uv[0]; z += u; m = 0xFF; do { m >>= mode; } while (0); mode = x->y; z &= m; t->u0 = z; if (m) x = 0; t->u1 = (arg3->uv[2] + u) & m; t->u2 = (arg3->uv[4] + u) & m; do { do { t->v0 = arg3->uv[1] + mode; } while (0); } while (0); t->v1 = arg3->uv[3] + mode; t->v2 = arg3->uv[5] + mode;
            t->tex = 1;
        } else {
            t->tex = 0;
        }
        t->lay = D_80049D74;
        t->f27 = D_80049D72;
        D_80049D70++;
    }
}

/* gfx_queue_line - Notes down one 3D line to be drawn in this picture, with its two ends and a colour for each end; at most 32 lines, any more are dropped. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 r, g, b, a; } C;
typedef struct { s32 x, y, z; } V;
typedef struct {
    s16 x, y, z, p0;
    s16 x2, y2, z2, p1;
    u8 r0, g0, b0;
    u8 r1, g1, b1;
    u16 semi : 1;
    u16 mode : 7;
    u16 id : 8;
} L;
extern C D_80048AD8;
extern s16 D_8004B390;
extern s32 D_8004B394;
extern s32 D_8004B398;
extern L D_8005A0A4[];

void gfx_queue_line(V *arg0, V *arg1, C *arg2, C *arg3) {
    C c = D_80048AD8;

    if (D_8004B390 < 32) {
        L *p = &D_8005A0A4[D_8004B390];

        p->x = arg0->x / 2048;
        p->y = arg0->y / 2048;
        p->z = arg0->z / 2048;
        D_8005A0A4[D_8004B390].x2 = arg1->x / 2048;
        D_8005A0A4[D_8004B390].y2 = arg1->y / 2048;
        D_8005A0A4[D_8004B390].z2 = arg1->z / 2048;
        D_8005A0A4[D_8004B390].semi = 0;
        if (arg2 != NULL) {
            D_8005A0A4[D_8004B390].r0 = arg2->r;
            D_8005A0A4[D_8004B390].g0 = arg2->g;
            D_8005A0A4[D_8004B390].b0 = arg2->b;
            D_8005A0A4[D_8004B390].semi = arg2->a != 0xFF;
        } else {
            D_8005A0A4[D_8004B390].r0 = c.r;
            D_8005A0A4[D_8004B390].g0 = c.g;
            D_8005A0A4[D_8004B390].b0 = c.b;
        }
        if (arg3 != NULL) {
            D_8005A0A4[D_8004B390].r1 = arg3->r;
            D_8005A0A4[D_8004B390].g1 = arg3->g;
            D_8005A0A4[D_8004B390].b1 = arg3->b;
            D_8005A0A4[D_8004B390].semi = arg2->a != 0xFF ? 1 : D_8005A0A4[D_8004B390].semi;
        } else {
            D_8005A0A4[D_8004B390].r1 = c.r;
            D_8005A0A4[D_8004B390].g1 = c.g;
            D_8005A0A4[D_8004B390].b1 = c.b;
        }
        D_8005A0A4[D_8004B390].mode = (u8)D_8004B394;
        D_8005A0A4[D_8004B390].id = D_8004B398;
        D_8004B390++;
    }
}

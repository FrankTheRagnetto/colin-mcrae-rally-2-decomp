/* gfx_move_exhaust_flame - Keeps an exhaust flame attached to the tail pipe of the moving car, switching between the two pipes if there are two. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad[0x18]; V3 f18, f24; } Mtx2;
typedef struct { u8 pad[0x6F4]; Mtx2 *f6F4; } Car;
typedef struct { u8 pad[0x10]; V3 pos; u8 pad1C[0x28]; s16 f44; } Obj;
extern s32 D_800D7188;
extern Car *D_800DE5D0[];
extern V3 D_800DEB40[];
extern V3 *D_800DEB50[][2];

void gfx_move_exhaust_flame(Obj *o) {
    V3 v;
    V3 *q;
    Car *c;
    s32 n = o->f44;

    if (n <= 0) {
        if (D_800DEB50[n][1] != 0) {
            D_800D7188 = (D_800D7188 + 1) % 2;
        } else {
            D_800D7188 = 0;
        }
        c = D_800DE5D0[n];
        q = &D_800DEB40[n];
        math_rotate_vector(q, D_800DEB50[n][D_800D7188], c->f6F4);
        v.x = c->f6F4->f24.x;
        v.y = c->f6F4->f24.y;
        v.z = c->f6F4->f24.z;
        o->pos.x += v.x;
        o->pos.y += v.y;
        o->pos.z += v.z;
        o->pos.x = q->x + o->pos.x;
        o->pos.y = q->y + o->pos.y;
        o->pos.z = q->z + o->pos.z;
    }
}

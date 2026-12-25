/* gfx_swirl_wheel_debris - Moves each loose bit thrown up by the wheels: it circles a little further every step, about ten degrees, at one of ten fixed distances, while staying with the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s32 r[10]; } Tab;
typedef struct { u8 p0[0x10]; V pos; u8 p1[0x10]; s32 f2C; u8 p2[8]; s16 ang; u8 p3[10]; s16 who; } Obj;
typedef struct { u8 p0[0x34]; s32 flags; } Def;
typedef struct { u8 p0[0x2A4]; V pos; } Car;
extern s16 D_80013140[];
extern Tab D_8005B7BC;
extern Car *D_800DE5D0[];
s32 math_mul_fixed(s32, s32);

void gfx_swirl_wheel_debris(Obj *o, Def *def) {
    Tab tab = D_8005B7BC;
    V v;
    s32 k, n, w;
    s16 ang;

    k = (((s32)o / 3) & 0xFFFFFF) % 10;
    n = (((s32)o / 7) & 0xFFFFFF) % 36;
    if (o->f2C == 0xC70000) {
        o->ang = n * 0x71;
    }
    o->ang += 0x71;
    if (o->ang > 0x1000) {
        o->ang -= 0x1000;
    }
    if (o->ang < 0) {
        o->ang += 0x1000;
    }
    if (def->flags & 0x400) {
        ang = o->ang;
    } else {
        ang = 0x1000 - o->ang;
    }
    v.x = math_mul_fixed(tab.r[k], D_80013140[(ang + 0x400) & 0xFFF] * 4);
    v.y = 0;
    v.z = math_mul_fixed(tab.r[k], D_80013140[ang & 0xFFF] * 4);
    w = o->who;
    if (w <= 0) {
        o->pos.x += v.x;
        o->pos.y += v.y;
        o->pos.z += v.z;
        o->pos.x += D_800DE5D0[w]->pos.x;
        o->pos.y += D_800DE5D0[w]->pos.y;
        o->pos.z += D_800DE5D0[w]->pos.z;
    }
}

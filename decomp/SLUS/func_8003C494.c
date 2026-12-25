/* gfx_switch_light - Switches a light of the 3D scene on, with its own colour, or off, by making its colour black. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
extern MATRIX D_8004B2D0;
typedef struct { s32 unk0; s32 r, g, b; s32 unk10, unk14; u8 on; s32 idx; } Light;
typedef struct { u8 pad[0x10]; Light *light; } Obj;

void gfx_switch_light(Obj *arg0, u8 arg1) {
    Light *p = arg0->light;
    s32 r, g, b;

    if (arg1) {
        r = p->r;
        g = p->g;
        b = p->b;
        D_8004B2D0.m[0][p->idx] = r >> 4;
        D_8004B2D0.m[1][p->idx] = g >> 4;
        D_8004B2D0.m[2][p->idx] = b >> 4;
        SetColorMatrix(&D_8004B2D0);
    } else {
        D_8004B2D0.m[0][p->idx] = 0;
        D_8004B2D0.m[1][p->idx] = 0;
        D_8004B2D0.m[2][p->idx] = 0;
        SetColorMatrix(&D_8004B2D0);
    }
    p->on = arg1;
}

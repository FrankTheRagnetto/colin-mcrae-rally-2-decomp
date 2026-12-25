/* gfx_clear_video_memory - Paints a rectangle of picture memory black, or a default area when none is given, taking extra care with the last column and the last row, which it blackens with thin lines. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u32 addr : 24; u32 len : 8; u8 r0, g0, b0, code; s16 x0, y0, x1, y1; } LINE_F2;
typedef struct { u8 pad[0x17]; u8 dtd; u8 p2[0x44]; } DRAWENV;
extern RECT D_80048970;
extern DRAWENV D_800585D4;

void gfx_clear_video_memory(RECT *r) {
    LINE_F2 l;
    RECT def = D_80048970;
    u8 a = 0;
    u8 b = 0;

    if (r == NULL) {
        r = &def;
    }
    if (r->x + r->w >= 0x400) {
        a = 1;
        r->w = 0x3FF - r->x;
    }
    if (r->y + r->h >= 0x200) {
        b = 1;
        r->h = 0x1FF - r->x;
    }
    ClearImage2_v3(r, 0, 0, 0);
    if (a || b) {
        SetDefDrawEnv(&D_800585D4, 0, 0, 0x400, 0x200);
        D_800585D4.dtd = 1;
        PutDrawEnv_v3(&D_800585D4);
        ((u8 *)&l)[3] = 3;
        l.code = 0x40;
        l.r0 = 0;
        l.g0 = 0;
        l.b0 = 0;
        l.code &= ~2;
        DrawSync_v2(0);
        if (b) {
            l.x0 = r->x;
            l.y0 = 0x1FF;
            l.x1 = r->x + r->w - 1;
            l.y1 = 0x1FF;
            DrawPrim_v2(&l);
            DrawSync_v2(0);
        }
        if (a) {
            l.x0 = 0x3FF;
            l.y0 = r->y;
            l.x1 = 0x3FF;
            l.y1 = r->y + r->h - 1;
            DrawPrim_v2(&l);
            DrawSync_v2(0);
        }
    }
}

/* hud_draw_rev_dial - Draws the picture of the rev counter dial centred on a given spot of the screen. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 unk0; s16 w, h; } Scr;
typedef struct { s32 x, y; } Pos;
typedef struct { u8 pad[0x20]; s16 w, h; } Img;
extern Scr *D_80049A00;
extern u8 D_800D7E54[];
extern u8 D_800D7EA8[];

void hud_draw_rev_dial(Pos *arg0, s32 arg1, Img *arg2) {
    RECT r;
    s16 x, y;
    s32 w, h;

    x = math_mul_fixed(D_80049A00->w << 0x10, arg0->x) >> 0x10;
    y = math_mul_fixed(D_80049A00->h << 0x10, arg0->y) >> 0x10;
    w = arg2->w;
    h = arg2->h;
    r.x = x - w / 2;
    r.y = y - h / 2;
    r.w = w;
    r.h = h;
    gfx_draw_picture_part(arg2, D_800D7E54, &r, D_800D7EA8, 0, 0);
}

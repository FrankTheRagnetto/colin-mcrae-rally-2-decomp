/* hud_draw_time - Draws a time as minutes, seconds and hundredths, or dashes when there is none, with an optional mark in front and an optional box behind it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u16 a; u16 cur; s16 w, h; u8 p0[0x30]; u8 f38[4]; } Env;
extern Env *D_80049A00;
extern u8 D_8005B91C[];
extern u8 D_8005B920[];
extern u8 D_8005B934[];
extern u8 D_800D7238[];
void sprintf(u8 *, u8 *, ...);
s32 text_measure_width(u8, u8 *);
s32 text_get_text_height(u8, u8 *);
void text_draw_string(u8, u8 *, s32, s32, u8 *, s32);
void gfx_draw_color_box(u8 *, RECT *, s32, s32);

void hud_draw_time(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 *arg7, u8 arg8) {
    u8 buf[16];
    u8 pre[8];
    RECT r;
    s32 x, m, t, sec, c;

    if (arg7 != NULL) {
        sprintf(pre, arg7);
    } else {
        sprintf(pre, D_8005B91C);
    }
    x = (arg3 * D_80049A00->w) >> 16;
    if (arg0 != -1) {
        m = arg0 / 6000;
        t = arg0 - m * 6000;
        sec = t / 100;
        t -= sec * 100;
        m %= 100;
        sprintf(buf, D_8005B920, pre, m, sec, t);
    } else {
        sprintf(buf, D_8005B934, pre);
    }
    if (arg8) {
        r.x = ((arg3 * D_80049A00->w) >> 16) - D_80049A00->w / 160 - 2;
        r.w = text_measure_width(arg1, buf) + D_80049A00->w / 80 + 4;
        r.y = ((arg4 * D_80049A00->h) >> 16) - D_80049A00->h / 240 - 2;
        r.h = text_get_text_height(arg1, buf) + D_80049A00->h / 320 + 4;
        gfx_draw_color_box(D_80049A00->f38, &r, arg5, 0);
    }
    text_draw_string(arg1, buf, x, (arg4 * D_80049A00->h) >> 16, D_800D7238, arg6);
}

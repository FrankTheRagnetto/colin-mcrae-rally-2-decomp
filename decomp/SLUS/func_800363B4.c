/* gfx_draw_picture_part - Draws a chosen part of a picture into a chosen rectangle of the screen, stretching or mirroring it if asked. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 a, b, c, kind; } K;
void gfx_draw_plain_picture(s32, R *, R *, K *, s32);
void gfx_draw_stretched_picture(s32, R *, R *, K *, s32, s32);

void gfx_draw_picture_part(s32 arg0, R *arg1, R *arg2, K *arg3, s32 arg4, s32 arg5) {
    R a, b;
    s32 w;

    if (arg1->w != arg2->w || arg1->h != arg2->h || (arg1->x & 1) || arg3->kind == 4 || arg4 != 0) {
        gfx_draw_stretched_picture(arg0, arg1, arg2, arg3, arg4, arg5);
        return;
    }
    a = *arg1;
    b = *arg2;
    w = a.w;
    do {
        if (w < 128) {
            a.w = b.w = w;
            gfx_draw_plain_picture(arg0, &a, &b, arg3, arg5);
        } else {
            a.w = b.w = 128;
            gfx_draw_plain_picture(arg0, &a, &b, arg3, arg5);
            b.x += 128;
            a.x += 128;
        }
        w -= 128;
    } while (w > 0);
}

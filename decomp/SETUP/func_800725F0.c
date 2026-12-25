/* menu_draw_stage_temperature - Draws the coloured temperature bar for a stage and writes the number under the bar at the right point of a scale from 20 below zero to 50. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } R;
typedef struct { s16 v[6]; } T;
typedef struct { s32 a; s16 w, h; } Env;
extern Env *D_80049A00;
extern u8 D_80054B6C[];
extern T D_8005B6E4;
extern u8 D_8005B6F0[];
extern u8 D_80077D6C[];
s8 *trk_get_stage_temperature(s32);
void gfx_draw_three_colour_bar(R *, s32, s32, T *);
s32 math_mul_fixed(s32, s32);
void sprintf(u8 *, u8 *, s16);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);

void menu_draw_stage_temperature(s32 arg0) {
    R r = (R){ D_80049A00->w * 28 / 640, D_80049A00->h * 367 / 480 - 10, D_80049A00->w * 256 / 640, D_80049A00->h / 40 };
    T t;
    s32 v, x, y;
    s8 b;
    s32 k;

    t = D_8005B6E4;
    gfx_draw_three_colour_bar(&r, 1, 11, &t);
    v = *trk_get_stage_temperature(arg0) << 16;
    k = math_mul_fixed(v + 0x140000, 0x3A9);
    if (k < 0) {
        k = 0;
    } else if (k > 0x10000) {
        k = 0x10000;
    }
    x = math_mul_fixed(r.w << 16, k) >> 16;
    x += r.x;
    y = r.y + r.h;
    sprintf(D_80054B6C, D_8005B6F0, v >> 16);
    text_draw_string(4, D_80054B6C, x, y, D_80077D6C, 18);
}

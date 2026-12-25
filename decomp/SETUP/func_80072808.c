/* menu_draw_weather_legend - Draws the key that explains the weather pictures: six pictures one above the other, each with its name. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 f0; s16 w, h; } Scr;
typedef struct { u8 pad[0x1C]; s32 f1C; s16 w, h; } Tex;
typedef struct { s16 x, y; u16 w, h; } Rect;
extern Scr *D_80049A00;
extern u8 D_80077D58[];
extern u8 D_80077D6C[];
extern u8 D_80077D74[];
extern s32 D_8007C81C;
extern s32 D_8007C820[];
extern Tex *D_8007C844[];
u8 text_get_language(void);
u8 track_get_rally(void);
u8 *text_get_string(s32);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, u8 *, u8 *, s32);
void gfx_draw_picture_part(Tex *, s32 *, Rect *, u8 *, s32, s32);

void menu_draw_weather_legend(void) {
    Rect r;
    s32 x, y, i, lo, hi, z;

    if (text_get_language() == 6) {
        x = 0x139;
        if (track_get_rally() == 3) {
            x = 0x148;
        }
    } else {
        x = 0x136;
        if (text_get_language() == 6) {
            x = 0x140;
        }
    }
    x = x * D_80049A00->w / 640;
    r.x = x - D_8007C844[0]->w / 2;
    r.w = D_8007C844[0]->w;
    r.h = D_8007C844[0]->h;
    lo = 0x93;
    hi = 0x17D;
    for (i = 0; i < D_8007C81C; i++) {
        y = (math_mul_fixed(i << 16, math_div_fixed((hi - lo) << 16, (D_8007C81C - 1) << 16)) >> 16);
        text_draw_typed(3, 5, 5, text_get_string(D_8007C820[i] + 0x99), x, (y + lo) * D_80049A00->h / 480 - 10, D_80077D6C, D_80077D74, 0x22);
        z = y + lo - 12;
        r.y = (z - D_8007C844[0]->h) * D_80049A00->h / 480 - 10;
        gfx_draw_picture_part(D_8007C844[D_8007C820[i]], &D_8007C844[D_8007C820[i]]->f1C, &r, D_80077D58, 0, 1);
    }
}

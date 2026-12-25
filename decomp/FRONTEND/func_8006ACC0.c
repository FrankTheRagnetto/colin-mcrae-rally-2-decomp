/* menu_draw_stage_map - Draws the small map of the highlighted stage on the stage choice screens, as a grid of 36 by 36 coloured tiles. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s32 f0; s16 w, h; } Scr;
typedef struct { u8 pad[0x20]; u16 w, h; } Tex;
typedef struct { s16 x, y; u16 w, h; } Rect;
extern Scr *D_80049A00;
extern Col D_8005B130;
extern Col D_800987E4[];
extern Rect D_8009AA90;
extern Tex *D_8009ACF4;
extern u8 *D_800BADB0[][11];
u8 track_get_rally(void);
void gfx_draw_solid_picture(Tex *, s32, Rect *, Col *);

void menu_draw_stage_map(s32 arg0, u8 arg1) {
    Col c = D_8005B130;
    s32 i, j, k, n;
    u8 *p;
    u8 b, v;

    D_8009AA90.w = D_8009ACF4->w;
    D_8009AA90.h = D_8009ACF4->h;
    if (arg1) {
        n = 8;
    } else {
        n = track_get_rally();
    }
    if (D_800BADB0[n][arg0] != NULL) {
        p = D_800BADB0[n][arg0];
        D_8009AA90.y = D_80049A00->h * 75 / 480;
        for (i = 0; i < 36; i++) {
            D_8009AA90.x = D_80049A00->w * 60 / 640;
            for (j = 0; j < 36; j += 4) {
                b = *p++;
                for (k = 0; k < 4; k++) {
                    switch (k) {
                    case 0:
                        v = b & 3;
                        break;
                    case 1:
                        v = (b & 0xC) >> 2;
                        break;
                    case 2:
                        v = (b & 0x30) >> 4;
                        break;
                    case 3:
                        v = b >> 6;
                        break;
                    }
                    if (v != 0) {
                        gfx_draw_solid_picture(D_8009ACF4, 0, &D_8009AA90, &D_800987E4[v]);
                    }
                    D_8009AA90.x += D_80049A00->w / 80;
                }
            }
            D_8009AA90.y += D_80049A00->h / 60;
        }
    }
}

/* menu_draw_single_runner - Draws one bright dot with a fading tail running along the main menu line; shown when the second row, the rally one, is selected. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s32 x, y; } V2;
typedef struct { s16 x, y; u16 w, h; } Rect;
typedef struct { u8 pad[0x1C]; s32 f1C; u16 w, h; } Tex;
typedef struct { s32 f0; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern Col D_8005B5D0;
extern Col D_8005B5D4;
extern Rect D_800A3D84;
extern s32 D_800A3D9C[];
extern s32 D_800A3F84;
extern Tex *D_800A491C[];
void menu_get_curve_point(s32, s32, V2 *);
void gfx_draw_picture_part(Tex *, s32 *, Rect *, Col *, s32, s32);

void menu_draw_single_runner(void) {
    V2 v;
    Col a = D_8005B5D0;
    Col b = D_8005B5D4;
    s32 i;

    for (i = 14; i >= 0; i--) {
        menu_get_curve_point(D_800A3F84, D_800A3D9C[i], &v);
        D_800A3D84.x = v.x * D_80049A00->w / 640 - 2;
        D_800A3D84.y = v.y * D_80049A00->h / 480 + 3;
        D_800A3D84.w = D_800A491C[i * 4 / 15]->w;
        D_800A3D84.h = D_800A491C[i * 4 / 15]->h;
        if (i == 0) {
            gfx_draw_picture_part(D_800A491C[0], &D_800A491C[0]->f1C, &D_800A3D84, &a, 0, 0);
        } else {
            gfx_draw_picture_part(D_800A491C[i * 4 / 15], &D_800A491C[i * 4 / 15]->f1C, &D_800A3D84, &b, 0, 0);
        }
    }
}

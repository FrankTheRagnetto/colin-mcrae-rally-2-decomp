/* menu_draw_page_heading - Draws the heading of a results page: several words in a row in small letters, with a thin upright line between one and the next. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p0; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
extern Scr *D_80049A00;
extern s8 D_80054B6C[];
extern u8 D_800D7198[];
extern Rect D_800DED5C;
#define WW (D_80049A00->w * 8 / 640)
s32 text_measure_width(s32, s8 *);
void text_draw_string(s32, s8 *, s16, s16, u8 *, s32);
void text_to_lowercase(s8 *);
void sprintf(s8 *, s8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);

void menu_draw_page_heading(s32 x0, s32 y, s8 *str, ...) {
    s8 *s = str; s32 x = x0;
    s8 **ap;
    

    D_800DED5C.y = y - D_80049A00->h / 16;
    D_800DED5C.w = 2;
    D_800DED5C.h = D_80049A00->h * 41 / 480;
    ap = &str + 1;
    while (s != 0) {
        text_to_lowercase(s);
        text_draw_string(2, s, x, y, D_800D7198, 0x11);
        sprintf(D_80054B6C, s);
        ap++; s = ap[-1];
        if (s != 0) {
            x += WW + text_measure_width(2, D_80054B6C); D_800DED5C.x = x;
            gfx_draw_color_box(D_80049A00->env, &D_800DED5C, D_800D7198, 0);
            x += WW + 2;
        }
    }
}

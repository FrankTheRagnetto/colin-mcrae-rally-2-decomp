/* menu_draw_path_step - Writes one step of the heading at the top of a menu screen, followed by a thin divider unless it is the last, and tells where the next step starts. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 unk0; s16 w, h; u8 a[0x30]; s32 d[4]; } Scr;
extern Scr *D_80049A00;
extern u8 D_80091978[];
extern RECT D_8009AA90;
void gfx_draw_color_box();
void text_draw_string(s32, u8 *, s16, s16, s32, s32);
s32 text_measure_width(s32, u8 *);

s32 menu_draw_path_step(s32 arg0, s32 arg1, s32 arg2, u8 arg3, u8 *arg4) {
    s32 m, a;

    text_draw_string(1, arg4, arg0, arg1, arg2, 0x11);
    if (arg3 == 0) {
        arg0 += text_measure_width(1, arg4) + D_80049A00->w / 128;
        D_8009AA90.x = arg0;
        a = (D_80049A00->h * 46) / 480; m = D_80049A00->h / 32 - 6; D_8009AA90.y = a - m;
        D_8009AA90.w = 1;
        D_8009AA90.h = (D_80049A00->h * 23) / 480;
        gfx_draw_color_box(D_80049A00->d, &D_8009AA90, D_80091978, 0);
        arg0 += D_80049A00->w / 128;
    }
    return arg0;
}

/* menu_draw_trophy_cell - Draws one small framed cell of the trophy page, with the picture of the trophy won, or empty if there is none. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct { u8 p[0x1C]; s32 f1C; s16 w, h; } SP;
typedef struct { s16 a, b, w, h; } SC;
extern SC *D_80049A00;
extern s32 D_80091974;
extern s32 D_80091978;
extern RC D_8009AA90;
extern SP *D_8009AE74[];
void menu_draw_box_outline(RC *, s32 *);
void gfx_draw_picture_part(SP *, s32 *, RC *, s32 *, s32, s32);

void menu_draw_trophy_cell(s32 arg0, s32 arg1, s32 arg2) {
    u32 i;
    D_8009AA90.x = arg0 - D_80049A00->w * 0x30 / 1280;
    D_8009AA90.y = arg1;
    D_8009AA90.w = D_80049A00->w * 0x30 / 640;
    D_8009AA90.h = D_80049A00->h * 0x1C / 480;
    menu_draw_box_outline(&D_8009AA90, &D_80091978);
    i = arg2 - 1;
    if (i < 3) {
        D_8009AA90.x = arg0 - D_8009AE74[i]->w / 2;
        D_8009AA90.y = arg1;
        D_8009AA90.w = D_8009AE74[i]->w;
        D_8009AA90.h = D_8009AE74[i]->h;
        gfx_draw_picture_part(D_8009AE74[i], &D_8009AE74[i]->f1C, &D_8009AA90, &D_80091974, 0, 0);
    }
}

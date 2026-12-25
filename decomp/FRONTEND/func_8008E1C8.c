/* menu_draw_letter_line - Draws the moving line of the main menu, made of 200 tiny letters that spell «colinmcrae» over and over. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { s32 x, y; } Pos;
typedef struct { u8 pad0[4]; s16 w; s16 h; } Screen;
extern Screen *D_80049A00;
extern Color D_8005B5CC;
extern s8 D_8009886C[];
extern s32 D_800A3F84;
extern s32 D_800A3F8C[];
void text_select_font(s32, Color *);
void menu_get_curve_point(s32, s32, Pos *);
s32 strlen(s8 *);
void text_draw_letter(s32, s16, s16);

void menu_draw_letter_line(void) {
    Pos p;
    Color c = D_8005B5CC;
    s32 i;

    text_select_font(0, &c);
    for (i = 0; i < 200; i++) {
        menu_get_curve_point(D_800A3F84, D_800A3F8C[i], &p);
        text_draw_letter(D_8009886C[i % strlen(D_8009886C)], p.x * D_80049A00->w / 640, p.y * D_80049A00->h / 480);
    }
}

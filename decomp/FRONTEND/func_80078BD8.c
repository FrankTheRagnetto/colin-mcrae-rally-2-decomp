/* menu_draw_language_choice - Draws the language page: the strip of languages at the bottom and, in the middle, the waving flag of the one selected. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[4]; s16 w; s16 h; } Screen;
typedef struct { u8 pad0[7]; s8 sel; } Menu;
typedef struct { u8 pad[0xD8]; } Page;
extern Screen *D_80049A00;
extern s32 D_80091014[];
extern Page D_80091028[];
void *menu_get_language_strip(void);

void menu_draw_language_choice(Menu *arg0) {
    s16 w;
    s32 a;
    s32 x;

    menu_draw_option_strip(menu_get_language_strip(), 1);
    w = D_80049A00->w;
    a = (w * 18) / 640;
    x = w / 2;
    x -= a * 9;
    menu_draw_waving_flag(x + (a - (w * 11) / 640) / 2, (D_80049A00->h * 100) / 480, &D_80091028[D_80091014[arg0->sel]], x);
}

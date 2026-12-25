/* menu_update_race_end_menu - Runs the menu shown over the scene after the race: reads the controller, moves the choice, slides the long result pages up and down, and opens the next page. (a best reading, not sure) */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[0x1A]; u8 count; u8 sel; } Menu;
typedef struct { s32 x0, x4, pressed; } Pad;
typedef struct { s16 x0, x2, x4, h; } Disp;
extern Disp *D_80049A00;
extern Menu *D_800D718C;
extern Menu *D_800D7190;
extern s32 D_800D71CC;
extern s32 D_800DED54;
extern Menu D_800DED64;
extern Menu D_800DF2D4;
extern Menu D_800DF674;
extern Menu D_800DF844;
extern Menu D_800DFBE4;
extern u8 D_800E11CD;
extern s32 D_800E11D0;
extern u8 D_800E11D8;
extern u8 D_800E11D9;
u8 race_get_view_count(void);
u8 gfx_is_fading(u8);
Pad *pad_get_state(s32);
u8 race_is_championship_finale(void);
void menu_start_slide(u8 *, s32, s32, s32, s32, s32, s32);
u8 menu_is_slide_running(u8 *);
s32 menu_step_slide(u8);
s32 math_mul_fixed(s32, s32);
Menu *menu_step_page(Menu *, s32);
s32 race_get_stopwatch(s32);

void menu_update_race_end_menu(void) {
    s32 i;
    s32 pad;
    Menu *next;

    for (i = 0; i < race_get_view_count(); i++) {
        if (gfx_is_fading(i)) {
            return;
        }
    }
    D_800D718C = D_800D7190;
    pad = pad_get_state(0)->pressed;
    if (race_is_championship_finale()) {
        pad &= 0x4000;
    }
    if (D_800D718C == &D_800DED64) {
        pad &= 0xEFFF;
    }
    if (D_800D718C == &D_800DF674 || D_800D718C == &D_800DF2D4 || D_800D718C == &D_800DF844 || D_800D718C == &D_800DFBE4) {
        pad &= 0x5050;
        if ((pad & 0x10) && D_800D718C->sel != 0) {
            menu_start_slide(&D_800E11CD, 2, 7, 0, 0x10000, 0, 0);
            D_800E11D9 = 1;
        } else if ((pad & 0x40) && D_800D718C->sel < D_800D718C->count - 1) {
            menu_start_slide(&D_800E11CD, 2, 7, 0, 0, 0x10000, 0);
            D_800E11D8 = 1;
        }
        if (menu_is_slide_running(&D_800E11CD)) {
            D_800D71CC = menu_step_slide(D_800E11CD);
            D_800E11D0 = math_mul_fixed(((D_80049A00->h * 0x34) / 480) << 16, D_800D71CC) >> 16;
        } else {
            D_800E11D8 = 0;
            D_800E11D9 = 0;
            D_800E11D0 = 0;
        }
    }
    next = menu_step_page(D_800D718C, pad);
    if (next != 0) {
        D_800DED54 = race_get_stopwatch(0);
        D_800D7190 = next;
    }
}

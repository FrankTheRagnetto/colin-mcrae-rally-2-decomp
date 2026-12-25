/* menu_build_championship_turns_page - Sets up the championship page that asks whether players race together on a split screen or take turns; with one controller only taking turns is possible. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad0[7]; s8 sel; u8 pad8[0xC]; s32 flags; } Menu;
extern Menu D_8009FC3C;
extern M2C_UNK D_8009EBEC;
extern M2C_UNK D_800A01AC;
extern M2C_UNK menu_draw_turns_choice;
extern M2C_UNK menu_allow_split_screen_row;
extern M2C_UNK menu_choose_play_together_or_turns;

void menu_build_championship_turns_page(s32 arg0) {
    menu_init_page(&D_8009FC3C, 0, 0x1E, 0, &D_8009EBEC, 0, 1, 0, 1);
    menu_add_page_line(&D_8009FC3C, 0, 0xBC, &D_800A01AC, &menu_choose_play_together_or_turns, -1);
    menu_add_page_line(&D_8009FC3C, 0, 0xBD, &D_800A01AC, &menu_choose_play_together_or_turns, -1);
    menu_set_page_hooks(&D_8009FC3C, 0, &menu_allow_split_screen_row, &menu_draw_turns_choice, 0);
    menu_finish_page(&D_8009FC3C, 0);
    if (pad_get_connected_mask() >= 2U) {
        D_8009FC3C.sel = arg0;
        D_8009FC3C.flags |= 0x10000;
    } else {
        D_8009FC3C.sel = 1;
        D_8009FC3C.flags &= ~0x10000;
    }
}

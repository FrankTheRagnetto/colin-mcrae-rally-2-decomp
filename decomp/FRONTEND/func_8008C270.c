/* menu_build_championship_players - Builds a one or two player page placed behind the arcade championship's difficulty page; no way to reach it was found, so it looks like a leftover. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_choose_arcade_players;
extern M2C_UNK D_8006AF90;
extern M2C_UNK D_8008A930;
extern M2C_UNK D_800A1CD8;
extern M2C_UNK D_800A2078;
extern M2C_UNK menu_update_player_count_page;

void menu_build_championship_players(s32 arg0) {
    void *temp_s0;

    menu_init_page(&D_800A1CD8, 0, 0x1C, 0, &D_800A2078, 0, 1, 0, 0);
    temp_s0 = &menu_choose_arcade_players;
    menu_add_action_line(&D_800A1CD8, 0, 0x188, temp_s0, -1);
    menu_add_action_line(&D_800A1CD8, 0, 0x189, temp_s0, -1);
    menu_set_page_hooks(&D_800A1CD8, &D_8008A930, &menu_update_player_count_page, &D_8006AF90, 0);
    menu_finish_page(&D_800A1CD8, 0);
    M2C_FIELD(&D_800A1CD8, s8 *, 7) = (s8) (arg0 - 1);
}

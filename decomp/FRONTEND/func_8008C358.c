/* menu_build_arcade_race_players - Builds the page that asks whether one or two people play the arcade single race; two needs a second controller plugged in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_choose_arcade_players;
extern M2C_UNK D_8006AF90;
extern M2C_UNK D_8008A930;
extern M2C_UNK D_8008C7BC;
extern M2C_UNK D_800A1B08;
extern M2C_UNK D_800A1EA8;

void menu_build_arcade_race_players(s32 arg0) {
    void *temp_s0;

    menu_init_page(&D_800A1EA8, 0, 0x1C, 0, &D_800A1B08, 0, 1, 0, 0);
    temp_s0 = &menu_choose_arcade_players;
    menu_add_action_line(&D_800A1EA8, 0, 0x188, temp_s0, -1);
    menu_add_action_line(&D_800A1EA8, 0, 0x189, temp_s0, -1);
    menu_set_page_hooks(&D_800A1EA8, &D_8008A930, &D_8008C7BC, &D_8006AF90, 0);
    menu_finish_page(&D_800A1EA8, 0);
    M2C_FIELD(&D_800A1EA8, s8 *, 0x1B) = (s8) (arg0 - 1);
}

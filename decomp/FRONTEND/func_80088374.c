/* menu_build_player_profile_page - Sets up the page where each player in turn says who they are before a game: load a driver from a memory card, make a new one, take a third choice, or pick one already in memory. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800703BC;
extern M2C_UNK D_80080CC0;
extern M2C_UNK D_80081D18;
extern M2C_UNK D_80084180;
extern M2C_UNK D_80084428;
extern M2C_UNK D_800846A8;
extern M2C_UNK D_800A01AC;
extern M2C_UNK D_800A037C;
extern M2C_UNK menu_start_guest_player;

void menu_build_player_profile_page(void) {
    s32 var_s0;

    menu_init_page(&D_800A01AC, 0, 0x21, 0, 0, 0, 1, 0, 1);
    menu_add_page_line(&D_800A01AC, 0, 0xEB, &D_800A037C, &D_800846A8, -1);
    menu_add_action_line(&D_800A01AC, 0, 0xCF, &D_80081D18, 0);
    menu_add_action_line(&D_800A01AC, 0, 0xCE, &menu_start_guest_player, 0);
    var_s0 = 0;
    do {
        menu_add_action_line(&D_800A01AC, 0, -1, &D_80084428, -1);
        var_s0 += 1;
    } while (var_s0 < 4);
    menu_set_page_hooks(&D_800A01AC, &D_80080CC0, 0, &D_800703BC, &D_80084180);
    menu_finish_page(&D_800A01AC, 0);
}

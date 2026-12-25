/* menu_build_restart_confirm - Builds the pause page that asks before starting the run again; in two of the game modes, time trial included, it adds a second kind of restart. The cursor starts on the last line, which does nothing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80061FCC;
extern M2C_UNK D_80066D10;
extern M2C_UNK D_80066D84;
extern M2C_UNK D_8006721C;
extern M2C_UNK D_800D91AC;
extern M2C_UNK D_800D9E5C;

void menu_build_restart_confirm(void) {
    menu_init_page(&D_800D9E5C, 0, 0, 0, &D_800D91AC, 0, 1, 0, 1);
    menu_add_action_line(&D_800D9E5C, 0, 0xF, &D_80066D10, 3);
    if ((race_get_game_mode() & 0xFF) != 2) {
        if ((race_get_game_mode() & 0xFF) == 3) {
            goto block_3;
        }
    } else {
block_3:
        menu_add_action_line(&D_800D9E5C, 0, 0x8B, &D_80066D84, 4);
    }
    menu_add_back_line(&D_800D9E5C, 0, 0xA6, 0, -1);
    menu_set_page_hooks(&D_800D9E5C, &D_8006721C, 0, &D_80061FCC, 0);
    menu_finish_page(&D_800D9E5C, 0);
}

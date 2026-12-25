/* menu_build_arcade_race_difficulty - Builds the difficulty page of the arcade single race for one player, with three levels that all lead to the track list. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006B3BC;
extern M2C_UNK D_80084344;
extern M2C_UNK D_8008AB7C;
extern M2C_UNK D_800A1B08;
extern M2C_UNK D_800A2248;
extern M2C_UNK D_800A3638;

void menu_build_arcade_race_difficulty(void) {
    menu_init_page(&D_800A2248, 0, 0x1D, 0, &D_800A1B08, 0, 1, 0, 1);
    menu_add_page_line(&D_800A2248, 0, 0xB9, &D_800A3638, &D_80084344, 0);
    menu_add_page_line(&D_800A2248, 0, 0xBA, &D_800A3638, &D_80084344, 0);
    menu_add_page_line(&D_800A2248, 0, 0xBB, &D_800A3638, &D_80084344, 0);
    menu_set_page_hooks(&D_800A2248, &D_8008AB7C, 0, &D_8006B3BC, 0);
    menu_finish_page(&D_800A2248, 0);
}

/* menu_build_single_race_options - Builds the options page of a one-player arcade race: number of laps, 1 to 10, number of rivals, 1 to 5, and a line to go on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_open_arcade_race_options;
extern M2C_UNK D_80071B54;
extern M2C_UNK D_80084F58;
extern M2C_UNK D_8008B054;
extern M2C_UNK D_800A3638;
extern M2C_UNK D_800A39D8;

void menu_build_single_race_options(void) {
    menu_init_page(&D_800A39D8, 0, 0x190, 0, &D_800A3638, 0, 1, 0, 1);
    menu_add_value_line(&D_800A39D8, 0, -1, 0xA, 0, 0, 0, 0, 0);
    menu_add_value_line(&D_800A39D8, 0, -1, 5, 0, 0, 0, 0, 1);
    menu_add_action_line(&D_800A39D8, 0, 0x67, &D_80084F58, -1);
    menu_set_page_hooks(&D_800A39D8, &menu_open_arcade_race_options, &D_8008B054, &D_80071B54, 0);
    menu_finish_page(&D_800A39D8, 0);
}

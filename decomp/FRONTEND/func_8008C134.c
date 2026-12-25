/* menu_build_duel_options - Builds the options page of a two-player arcade race: how the race is won, the laps or time gap needed, help for the driver behind, and a line to go on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80072720;
extern M2C_UNK D_80083648;
extern M2C_UNK D_80085000;
extern M2C_UNK D_80085418;
extern M2C_UNK D_800A3638;
extern M2C_UNK D_800A3BA8;

void menu_build_duel_options(void) {
    menu_init_page(&D_800A3BA8, 0, 0x190, 0, &D_800A3638, 0, 1, 0, 1);
    menu_add_value_line(&D_800A3BA8, 0, -1, 3, 0, 0, 0, 0, 3);
    menu_add_value_line(&D_800A3BA8, 0, -1, 5, 0, 0, 0, 0, -1);
    menu_add_value_line(&D_800A3BA8, 0, -1, 5, 0, 0, 0, 0, 2);
    menu_add_action_line(&D_800A3BA8, 0, 0x67, &D_80085000, -1);
    menu_set_page_hooks(&D_800A3BA8, &D_80085418, &D_80083648, &D_80072720, 0);
    menu_finish_page(&D_800A3BA8, 0);
}

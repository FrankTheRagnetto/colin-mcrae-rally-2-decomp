/* menu_build_arcade_race_tracks - Builds the track page of the arcade single race, listing the eight arcade tracks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800749EC;
extern M2C_UNK D_8008A464;
extern M2C_UNK D_8008B054;
extern M2C_UNK D_8008B07C;
extern M2C_UNK D_800A2248;
extern M2C_UNK D_800A3638;

void menu_build_arcade_race_tracks(void) {
    menu_init_page(&D_800A3638, 0, 0x25, 0, &D_800A2248, 0, 1, 0, 0);
    menu_add_action_line(&D_800A3638, 0, 0xE3, &D_8008B07C, -1);
    menu_add_action_line(&D_800A3638, 0, 0xE4, &D_8008B07C, -1);
    menu_add_action_line(&D_800A3638, 0, 0xE5, &D_8008B07C, -1);
    menu_add_action_line(&D_800A3638, 0, 0xE6, &D_8008B07C, -1);
    menu_add_action_line(&D_800A3638, 0, 0xE7, &D_8008B07C, -1);
    menu_add_action_line(&D_800A3638, 0, 0xE8, &D_8008B07C, -1);
    menu_add_action_line(&D_800A3638, 0, 0xE9, &D_8008B07C, -1);
    menu_add_action_line(&D_800A3638, 0, 0xEA, &D_8008B07C, -1);
    menu_set_page_hooks(&D_800A3638, &D_8008A464, &D_8008B054, &D_800749EC, 0);
    menu_finish_page(&D_800A3638, 0);
}

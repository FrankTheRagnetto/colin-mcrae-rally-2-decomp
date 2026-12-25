/* menu_build_full_name_entry_page - Sets up the page where a player spells the longer name of a driver profile, from three rows of ten characters. Some special names switch on the game's secrets. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006D648;
extern M2C_UNK D_800822D4;
extern M2C_UNK D_8008486C;
extern M2C_UNK D_800848E0;
extern M2C_UNK D_80084908;
extern M2C_UNK D_800A054C;
extern M2C_UNK D_800A071C;

void menu_build_full_name_entry_page(void) {
    menu_init_page(&D_800A071C, 0, 0x8C, 0, &D_800A054C, 0, 1, 0, 1);
    menu_add_grid_line(&D_800A071C, 0, -1, 0xA, 0, 1, 0, &D_800822D4, 0);
    menu_add_grid_line(&D_800A071C, 0, -1, 0xA, 0, 1, 0, &D_800822D4, 1);
    menu_add_grid_line(&D_800A071C, 0, -1, 0xA, 0, 1, 0, &D_800822D4, 2);
    menu_set_page_hooks(&D_800A071C, &D_8008486C, &D_80084908, &D_8006D648, &D_800848E0);
    menu_finish_page(&D_800A071C, 0);
}

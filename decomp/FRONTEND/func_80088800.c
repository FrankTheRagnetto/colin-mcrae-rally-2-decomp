/* menu_build_profile_date - Prepares the page where a new player profile gets its date: three adjustable lines for year, month and day, then a line to confirm. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006DC54;
extern M2C_UNK D_80084974;
extern M2C_UNK D_80084A1C;
extern M2C_UNK D_80084AB4;
extern M2C_UNK D_80084B84;
extern M2C_UNK D_800A071C;
extern M2C_UNK D_800A08EC;

void menu_build_profile_date(void) {
    menu_init_page(&D_800A08EC, 0, 0x8D, 0, &D_800A071C, 0, 1, 0, 1);
    menu_add_value_line(&D_800A08EC, 0, -1, 0xFF, 0x64, 1, 0, 0, 0);
    menu_add_value_line(&D_800A08EC, 0, -1, 0xC, 0, 1, 0, 0, 1);
    menu_add_value_line(&D_800A08EC, 0, -1, 0x1F, 0, 1, 0, 0, 2);
    menu_add_action_line(&D_800A08EC, 0, 0x67, &D_80084974, -1);
    menu_set_page_hooks(&D_800A08EC, &D_80084AB4, &D_80084A1C, &D_8006DC54, &D_80084B84);
    menu_finish_page(&D_800A08EC, 0);
}

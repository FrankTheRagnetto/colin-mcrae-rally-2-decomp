/* menu_build_game_records_page - Sets up the menu of the game's best results, with five lines that each open a different table of records. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_open_records_menu;
extern M2C_UNK D_80078D08;
extern M2C_UNK D_8009D28C;
extern M2C_UNK D_8009DB9C;
extern M2C_UNK D_8009DD6C;
extern M2C_UNK D_8009DF3C;
extern M2C_UNK D_8009E10C;
extern M2C_UNK D_8009E2DC;
extern M2C_UNK D_8009E4AC;

void menu_build_game_records_page(void) {
    menu_init_page(&D_8009DB9C, 0, 0x16, 0, &D_8009D28C, 0, 1, 0, 1);
    menu_add_page_line(&D_8009DB9C, 0, 0x14B, &D_8009DD6C, 0, -1);
    menu_add_page_line(&D_8009DB9C, 0, 0x14C, &D_8009DF3C, 0, -1);
    menu_add_page_line(&D_8009DB9C, 0, 0x14D, &D_8009E10C, 0, -1);
    menu_add_page_line(&D_8009DB9C, 0, 0x14E, &D_8009E2DC, 0, -1);
    menu_add_page_line(&D_8009DB9C, 0, 0x14F, &D_8009E4AC, 0, -1);
    menu_set_page_hooks(&D_8009DB9C, &menu_open_records_menu, 0, &D_80078D08, 0);
    menu_finish_page(&D_8009DB9C, 0);
}

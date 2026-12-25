/* menu_build_settings_file - Prepares the page with two choices, load or save the game settings on the memory card. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80069390;
extern M2C_UNK D_80082D00;
extern M2C_UNK D_80082E44;
extern M2C_UNK D_8009D28C;
extern M2C_UNK D_8009E67C;

void menu_build_settings_file(void) {
    menu_init_page(&D_8009E67C, 0, 0x17, 0, &D_8009D28C, 0, 1, 0, 1);
    menu_add_action_line(&D_8009E67C, 0, 0x8A, &D_80082D00, -1);
    menu_add_action_line(&D_8009E67C, 0, 0x8B, &D_80082E44, -1);
    menu_set_page_hooks(&D_8009E67C, 0, 0, &D_80069390, 0);
    menu_finish_page(&D_8009E67C, 0);
}

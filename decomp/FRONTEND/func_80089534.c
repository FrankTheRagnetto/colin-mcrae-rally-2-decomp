/* menu_build_screen_position - Prepares the page for centring the picture on the television. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009D45C;
extern M2C_UNK D_8009D62C;
extern M2C_UNK menu_draw_screen_position;
extern M2C_UNK menu_update_screen_position_page;
extern M2C_UNK menu_ignore_screen_position_confirm;

void menu_build_screen_position(void) {
    menu_init_page(&D_8009D62C, 0, 0x14, 0, &D_8009D45C, 0, 1, 0, 1);
    menu_add_back_line(&D_8009D62C, 0, -1, &menu_ignore_screen_position_confirm, -1);
    menu_set_page_hooks(&D_8009D62C, 0, &menu_update_screen_position_page, &menu_draw_screen_position, 0);
    menu_finish_page(&D_8009D62C, 0);
}

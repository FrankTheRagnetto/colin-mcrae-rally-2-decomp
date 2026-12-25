/* menu_build_display_options_page - Sets up the display options: screen position, how the split screen is divided, ghost car on or off, miles or kilometres per hour, and a line that accepts the changes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009D28C;
extern M2C_UNK D_8009D45C;
extern M2C_UNK D_8009D62C;
extern M2C_UNK menu_draw_display_options;
extern M2C_UNK menu_open_display_options;
extern M2C_UNK menu_store_display_options;
extern M2C_UNK menu_remember_screen_position;

void menu_build_display_options_page(void) {
    menu_init_page(&D_8009D45C, 0, 0x14, 0, &D_8009D28C, 0, 1, 0, 1);
    menu_add_page_line(&D_8009D45C, 0, 0x8F, &D_8009D62C, &menu_remember_screen_position, -1);
    menu_add_value_line(&D_8009D45C, 0, 0x91, 2, 0, 0, 0, 0, 0);
    menu_add_value_line(&D_8009D45C, 0, 0x93, 2, 0, 0, 0, 0, 2);
    menu_add_value_line(&D_8009D45C, 0, 0x96, 2, 0, 0, 0, 0, 3);
    menu_add_page_line(&D_8009D45C, 0, 0x67, M2C_FIELD(&D_8009D45C, M2C_UNK **, 8), &menu_store_display_options, -1);
    menu_set_page_hooks(&D_8009D45C, &menu_open_display_options, 0, &menu_draw_display_options, 0);
    menu_finish_page(&D_8009D45C, 0);
}

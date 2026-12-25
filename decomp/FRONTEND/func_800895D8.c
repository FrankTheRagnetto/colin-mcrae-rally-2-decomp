/* menu_build_unused_display_page - Prepares a page under the display options that only shows one line of text; none of the menu code read leads to it, so it looks like a leftover. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_open_blank_page_stub;
extern M2C_UNK menu_draw_graphics_placeholder;
extern M2C_UNK D_8009D45C;
extern M2C_UNK D_8009D7FC;

void menu_build_unused_display_page(void) {
    menu_init_page(&D_8009D7FC, 0, 0x8E, 0, &D_8009D45C, 0, 1, 0, 1);
    menu_set_page_hooks(&D_8009D7FC, &menu_open_blank_page_stub, 0, &menu_draw_graphics_placeholder, 0);
    menu_finish_page(&D_8009D7FC, 0);
}

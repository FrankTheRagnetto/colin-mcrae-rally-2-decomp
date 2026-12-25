/* menu_build_unused_driver_page - Prepares a page with a title and no choices under the driver menu; none of the menu code read leads to it, so it looks like a leftover. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_draw_plain_list;
extern M2C_UNK D_8009B92C;
extern M2C_UNK D_8009BAFC;

void menu_build_unused_driver_page(void) {
    menu_init_page(&D_8009BAFC, 0, 0x1A, 0, &D_8009B92C, 0, 1, 0, 1);
    menu_set_page_hooks(&D_8009BAFC, 0, 0, &menu_draw_plain_list, 0);
    menu_finish_page(&D_8009BAFC, 0);
}

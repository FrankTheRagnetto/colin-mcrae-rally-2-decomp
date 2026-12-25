/* menu_build_exit_without_choice - Prepares an empty page that closes the menus without saying what to start; none of the menu code read leads to it, so it looks like a leftover. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80083F68;
extern M2C_UNK D_8009B75C;
extern M2C_UNK D_800A193C;

void menu_build_exit_without_choice(void) {
    menu_init_page(&D_800A193C, 0, -1, 0, &D_8009B75C, 0, 1, 0, 0);
    menu_set_page_hooks(&D_800A193C, 0, &D_80083F68, 0, 0);
    menu_finish_page(&D_800A193C, 0);
}

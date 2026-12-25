/* menu_build_race_launch - Prepares the empty last page of the menus: arriving on it starts the chosen race or the self-playing demo. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80083ED8;
extern M2C_UNK D_8009D0BC;

void menu_build_race_launch(void) {
    menu_init_page(&D_8009D0BC, 0, 0, 0, 0, 0, 1, 0, 1);
    menu_set_page_hooks(&D_8009D0BC, 0, &D_80083ED8, 0, 0);
    menu_finish_page(&D_8009D0BC, 0);
}

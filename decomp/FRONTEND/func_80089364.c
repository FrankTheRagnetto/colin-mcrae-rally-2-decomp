/* menu_build_trophy_page - Prepares the page that shows the trophies a driver has won. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80069B50;
extern M2C_UNK D_8009BCCC;
extern M2C_UNK D_8009CB4C;

void menu_build_trophy_page(void) {
    menu_init_page(&D_8009CB4C, 0, 0x84, 0, &D_8009BCCC, 0, 1, 0, 1);
    menu_add_action_line(&D_8009CB4C, 0, 0x82, 0, 0);
    menu_set_page_hooks(&D_8009CB4C, 0, 0, &D_80069B50, 0);
    menu_finish_page(&D_8009CB4C, 0);
}

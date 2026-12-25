/* menu_build_credits - Prepares the page with the rolling credits, opened from the main menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80074D0C;
extern M2C_UNK D_8009B75C;
extern M2C_UNK D_8009EA1C;
extern M2C_UNK menu_restart_credits_scroll;

void menu_build_credits(void) {
    menu_init_page(&D_8009EA1C, 0, 0x34, 0, &D_8009B75C, 0, 1, 0, 0);
    menu_add_action_line(&D_8009EA1C, 0, -1, 0, 0);
    menu_set_page_hooks(&D_8009EA1C, &menu_restart_credits_scroll, 0, &D_80074D0C, 0);
    menu_finish_page(&D_8009EA1C, 0);
}

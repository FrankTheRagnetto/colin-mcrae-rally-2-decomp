/* menu_build_driver_details - Prepares the page that shows a driver's personal details: two names and a date. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80069518;
extern M2C_UNK D_8009BCCC;
extern M2C_UNK D_8009BE9C;

void menu_build_driver_details(void) {
    menu_init_page(&D_8009BE9C, 0, 0x5A, 0, &D_8009BCCC, 0, 1, 0, 1);
    menu_add_action_line(&D_8009BE9C, 0, -1, 0, -1);
    menu_set_page_hooks(&D_8009BE9C, 0, 0, &D_80069518, 0);
    menu_finish_page(&D_8009BE9C, 0);
}

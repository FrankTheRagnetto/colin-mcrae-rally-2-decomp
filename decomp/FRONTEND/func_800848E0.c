/* menu_close_driver_full_name - Leaves the page for the longer driver name: gives the menus back to the first controller and restores the normal reading of the direction buttons. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_close_driver_full_name(void) {
    menu_set_active_pad(0);
    menu_set_diagonals_allowed(0);
}

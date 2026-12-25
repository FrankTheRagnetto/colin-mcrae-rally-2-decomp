/* menu_close_driver_birth_date - Leaves the driver's date page and gives the menus back to the first controller. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_close_driver_birth_date(void) {
    menu_set_active_pad(0);
}

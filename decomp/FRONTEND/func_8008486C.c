/* menu_open_driver_full_name - Opens the page where the longer name of a driver is typed: gives control to that driver's pad and puts the cursor on the first key, or on the last one when coming back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8009AF45;

void menu_open_driver_full_name(void *arg0, u8 arg1) {
    menu_set_diagonals_allowed(1);
    D_8009AF45 = 1;
    menu_set_active_pad(menu_get_edited_player());
    if (arg1) {
        M2C_FIELD(arg0, s8 *, 7) = 2;
        M2C_FIELD(arg0, s8 *, 0x43) = (s8) (M2C_FIELD(arg0, u8 *, 0x42) - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 7) = 0;
    M2C_FIELD(arg0, s8 *, 0x1B) = 0;
}

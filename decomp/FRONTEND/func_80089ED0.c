/* menu_get_driver_select_page - Gives access to the menu page where each player in turn picks a driver profile: load one, make a new one, or use one of the four in memory. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A01AC;

M2C_UNK *menu_get_driver_select_page(void) {
    return &D_800A01AC;
}

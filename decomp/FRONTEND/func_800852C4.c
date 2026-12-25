/* menu_set_driver_return_page - Remembers which page the game must go back to if the first player backs out of the driver choice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098824;

void menu_set_driver_return_page(s32 arg0) {
    D_80098824 = arg0;
}

/* menu_is_first_opening - Tells whether the menus are opening for the first time since the game was switched on. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8004925C;

u8 menu_is_first_opening(void) {
    return D_8004925C;
}

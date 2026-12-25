/* menu_set_first_opening - Records whether the next opening of the menus counts as the first one; it is cleared once they have opened. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8004925C;

void menu_set_first_opening(s8 arg0) {
    D_8004925C = arg0;
}

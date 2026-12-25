/* menu_set_diagonals_allowed - Allows or blocks pressing two arrow directions at once; allowed only on the two pages where a name is typed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8004BC81;

void menu_set_diagonals_allowed(s8 arg0) {
    D_8004BC81 = arg0;
}

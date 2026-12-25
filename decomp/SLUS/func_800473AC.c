/* menu_get_step_buttons - Gives the buttons received by the last menu step, for pages that need their own cursor rules. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004BC84;

s32 menu_get_step_buttons(void) {
    return D_8004BC84;
}

/* menu_get_main_choice_before - Tells which line of the main menu was selected before the current one, so the picture can change from the old one to the new one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098828;

s32 menu_get_main_choice_before(void) {
    return D_80098828;
}

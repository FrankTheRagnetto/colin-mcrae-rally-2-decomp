/* menu_set_profile_editing - Notes whether the player is in the driver profile pages opened from the main menu, instead of picking a profile before a race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8009AAE0;

void menu_set_profile_editing(s8 arg0) {
    D_8009AAE0 = arg0;
}

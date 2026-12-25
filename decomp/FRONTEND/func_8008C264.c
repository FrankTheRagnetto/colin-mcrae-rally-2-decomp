/* menu_get_single_race_options - Hands over the options page of the one-player arcade race, so that other pages can open it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A39D8;

M2C_UNK *menu_get_single_race_options(void) {
    return &D_800A39D8;
}

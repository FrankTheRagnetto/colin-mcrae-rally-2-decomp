/* menu_get_arcade_champ_level_page - Hands over the page that asks for the difficulty when starting an arcade championship. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A2078;

M2C_UNK *menu_get_arcade_champ_level_page(void) {
    return &D_800A2078;
}

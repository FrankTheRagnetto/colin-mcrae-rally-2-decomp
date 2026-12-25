/* menu_get_single_rally_turns_page - Gives access to the menu page, for a two-player single rally, that asks whether to race together on a split screen or one after the other. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009FE0C;

M2C_UNK *menu_get_single_rally_turns_page(void) {
    return &D_8009FE0C;
}

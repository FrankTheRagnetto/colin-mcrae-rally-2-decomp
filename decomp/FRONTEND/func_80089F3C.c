/* menu_get_challenge_gearbox_page - Gives access to the page where a player of the knock-out challenge picks the gears; there is no car choice in this mode. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A159C;

M2C_UNK *menu_get_challenge_gearbox_page(void) {
    return &D_800A159C;
}

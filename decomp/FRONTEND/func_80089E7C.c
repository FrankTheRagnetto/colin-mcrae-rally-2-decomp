/* menu_get_start_race_page - Gives access to the empty last page of the menus: opening it makes the game leave the menus and start the race or the self-playing demo. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009D0BC;

M2C_UNK *menu_get_start_race_page(void) {
    return &D_8009D0BC;
}

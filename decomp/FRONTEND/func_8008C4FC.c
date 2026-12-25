/* menu_build_arcade_race_gearbox - Builds the gearbox page of the arcade single race: one line that switches between automatic and manual. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006F650;
extern M2C_UNK D_8008AC14;
extern M2C_UNK D_8008ACA0;
extern M2C_UNK D_8008AEAC;
extern M2C_UNK D_800A2B58;
extern M2C_UNK D_800A30C8;

void menu_build_arcade_race_gearbox(void) {
    menu_init_page(&D_800A30C8, 0, 0x97, 0, &D_800A2B58, 0, 1, 0, 1);
    menu_add_value_line(&D_800A30C8, 0, 0x88, 2, 0, 0, 0, &D_8008AEAC, 0x88);
    menu_set_page_hooks(&D_800A30C8, &D_8008AC14, &D_8008ACA0, &D_8006F650, 0);
    menu_finish_page(&D_800A30C8, 0);
}

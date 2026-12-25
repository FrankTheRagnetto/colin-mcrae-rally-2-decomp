/* menu_build_rally_gearbox_choice - Prepares the page that asks for automatic or manual gears after the car has been chosen for a rally game. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006EB48;
extern M2C_UNK D_80082770;
extern M2C_UNK D_80084BA4;
extern M2C_UNK D_80085E50;
extern M2C_UNK D_800A0ABC;
extern M2C_UNK D_800A0C8C;

void menu_build_rally_gearbox_choice(void) {
    menu_init_page(&D_800A0C8C, 0, 0x97, 0, &D_800A0ABC, 0, 1, 0, 1);
    menu_add_value_line(&D_800A0C8C, 0, 0x88, 2, 0, 0, 0, &D_80082770, 0);
    menu_set_page_hooks(&D_800A0C8C, &D_80084BA4, &D_80085E50, &D_8006EB48, 0);
    menu_finish_page(&D_800A0C8C, 0);
}

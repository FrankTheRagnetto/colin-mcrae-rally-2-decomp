/* menu_build_arcade_lap_records - Prepares the page with the record times of everybody on the eight arcade tracks. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007E5C8;
extern M2C_UNK D_8009DB9C;
extern M2C_UNK D_8009E4AC;

void menu_build_arcade_lap_records(void) {
    menu_init_page(&D_8009E4AC, 0, 0x14F, 0, &D_8009DB9C, 0, 1, 0, 0);
    menu_add_action_line(&D_8009E4AC, 0, -1, 0, -1);
    menu_set_page_hooks(&D_8009E4AC, 0, 0, &D_8007E5C8, 0);
    menu_finish_page(&D_8009E4AC, 0);
}

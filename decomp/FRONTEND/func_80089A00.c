/* menu_build_own_lap_records - Prepares the page with one driver's own record times on the eight arcade tracks. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007F034;
extern M2C_UNK D_8009C06C;
extern M2C_UNK D_8009C97C;

void menu_build_own_lap_records(void) {
    menu_init_page(&D_8009C97C, 0, 0x14F, 0, &D_8009C06C, 0, 1, 0, 0);
    menu_add_action_line(&D_8009C97C, 0, -1, 0, -1);
    menu_set_page_hooks(&D_8009C97C, 0, 0, &D_8007F034, 0);
    menu_finish_page(&D_8009C97C, 0);
}

/* menu_build_rally_car_choice - Prepares the car choice page of the rally games: one line for each of the 21 cars, each leading to the gearbox page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006E688;
extern M2C_UNK D_80084C9C;
extern M2C_UNK D_80084D84;
extern M2C_UNK D_80085E50;
extern M2C_UNK D_800A0ABC;
extern M2C_UNK D_800A0C8C;
extern M2C_UNK menu_build_car_list;

void menu_build_rally_car_choice(void) {
    menu_init_page(&D_800A0ABC, 0, 0x33, 0, 0, 0, 1, 0, 0);
    menu_add_page_line(&D_800A0ABC, 0, 0x98, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0x99, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0x9A, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0x9B, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0x9C, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0x9D, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0x9E, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0x9F, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA0, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA1, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA2, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA3, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA4, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA5, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA6, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA7, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA8, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xA9, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xAA, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xAB, &D_800A0C8C, &D_80084C9C, -1);
    menu_add_page_line(&D_800A0ABC, 0, 0xAC, &D_800A0C8C, &D_80084C9C, -1);
    menu_set_page_hooks(&D_800A0ABC, &menu_build_car_list, &D_80085E50, &D_8006E688, &D_80084D84);
    menu_finish_page(&D_800A0ABC, 0);
}

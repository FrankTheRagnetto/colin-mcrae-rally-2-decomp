/* menu_build_championship_cars - Builds the car page of the arcade championship, with room for all 21 cars; each one leads to the gearbox page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006F19C;
extern M2C_UNK D_8008ACA0;
extern M2C_UNK D_8008ACC8;
extern M2C_UNK D_800A2418;
extern M2C_UNK D_800A2988;
extern M2C_UNK D_800A2EF8;
extern M2C_UNK menu_fill_arcade_car_list;

void menu_build_championship_cars(void) {
    menu_init_page(&D_800A2988, 0, 0x33, 0, &D_800A2418, 0, 1, 0, 0);
    menu_add_page_line(&D_800A2988, 0, 0x98, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0x99, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0x9A, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0x9B, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0x9C, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0x9D, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0x9E, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0x9F, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA0, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA1, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA2, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA3, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA4, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA5, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA6, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA7, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA8, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xA9, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xAA, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xAB, &D_800A2EF8, &D_8008ACC8, -1);
    menu_add_page_line(&D_800A2988, 0, 0xAC, &D_800A2EF8, &D_8008ACC8, -1);
    menu_set_page_hooks(&D_800A2988, &menu_fill_arcade_car_list, &D_8008ACA0, &D_8006F19C, 0);
    menu_finish_page(&D_800A2988, 0);
}

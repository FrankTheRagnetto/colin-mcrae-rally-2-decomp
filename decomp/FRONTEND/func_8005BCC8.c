/* menu_build_controller_pages - Builds the controller section of the options menu: choose a controller, its settings page, the button page with seven actions, and the calibration page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8005BA3C;
extern M2C_UNK D_8005C13C;
extern M2C_UNK D_8005C1B4;
extern M2C_UNK D_8005C40C;
extern M2C_UNK D_8005C7C4;
extern M2C_UNK D_8005C948;
extern M2C_UNK D_8005CD2C;
extern M2C_UNK D_8005CDB8;
extern M2C_UNK D_8005CE0C;
extern M2C_UNK D_8005CE84;
extern M2C_UNK D_8005CEE4;
extern M2C_UNK D_8005CF68;
extern M2C_UNK D_8005D090;
extern M2C_UNK D_8007825C;
extern M2C_UNK D_80099C64;
extern M2C_UNK D_80099E34;
extern M2C_UNK D_8009A004;
extern M2C_UNK D_8009A1D4;
extern M2C_UNK menu_save_controller_options;

void menu_build_controller_pages(void) {
    menu_init_page(&D_80099C64, 0, 0x18, 0, menu_get_options_page(), 0, 1, 0, 1);
    menu_add_page_line(&D_80099C64, 0, -1, &D_80099E34, &D_8005C40C, 0);
    menu_add_page_line(&D_80099C64, 0, -1, &D_80099E34, &D_8005C40C, 0);
    menu_set_page_hooks(&D_80099C64, &D_8005CD2C, &D_8005CEE4, &D_8007825C, 0);
    menu_finish_page(&D_80099C64, 0);
    menu_init_page(&D_80099E34, 0, 0x18, 0, &D_80099C64, 0, 1, 0, 1);
    menu_add_value_line(&D_80099E34, 0, 0x180, 2, 0, 1, 0, 0, 1);
    menu_add_value_line(&D_80099E34, 0, 0x195, 2, 0, 1, 0, 0, 2);
    menu_add_value_line(&D_80099E34, 0, 0x196, 2, 0, 1, 0, 0, 3);
    menu_add_value_line(&D_80099E34, 0, 0x181, 2, 0, 1, 0, 0, 4);
    menu_add_value_line(&D_80099E34, 0, 0x182, 2, 0, 1, 0, 0, 5);
    menu_add_page_line(&D_80099E34, 0, 0x183, &D_8009A1D4, NULL, 6);
    menu_add_page_line(&D_80099E34, 0, 0x184, &D_8009A004, &D_8005CF68, 7);
    menu_add_back_line(&D_80099E34, 0, 0x67, &menu_save_controller_options, 0xA);
    menu_set_page_hooks(&D_80099E34, &D_8005C1B4, &D_8005CE84, &D_8007825C, 0);
    menu_finish_page(&D_80099E34, 0);
    menu_init_page(&D_8009A004, 0, 0x184, 0, &D_80099E34, 0, 1, 0, 1);
    menu_add_page_line(&D_8009A004, 0, 0x6D, NULL, &D_8005CE0C, 8);
    menu_add_page_line(&D_8009A004, 0, 0x6E, NULL, &D_8005CE0C, 8);
    menu_add_page_line(&D_8009A004, 0, 0x6F, NULL, &D_8005CE0C, 8);
    menu_add_page_line(&D_8009A004, 0, 0x70, NULL, &D_8005CE0C, 8);
    menu_add_page_line(&D_8009A004, 0, 0x71, NULL, &D_8005CE0C, 8);
    menu_add_page_line(&D_8009A004, 0, 0x72, NULL, &D_8005CE0C, 8);
    menu_add_page_line(&D_8009A004, 0, 0x73, NULL, &D_8005CE0C, 8);
    menu_add_back_line(&D_8009A004, 0, 0x67, &D_8005C948, 0xC);
    menu_set_page_hooks(&D_8009A004, &D_8005CDB8, &D_8005C7C4, &D_8007825C, 0);
    menu_finish_page(&D_8009A004, 0);
    menu_init_page(&D_8009A1D4, 0, -1, 0, &D_80099E34, 0, 1, 0, 1);
    menu_add_page_line(&D_8009A1D4, 0, -1, NULL, NULL, 0);
    menu_set_page_hooks(&D_8009A1D4, &D_8005C13C, &D_8005BA3C, &D_8005D090, 0);
    menu_finish_page(&D_8009A1D4, 0);
}

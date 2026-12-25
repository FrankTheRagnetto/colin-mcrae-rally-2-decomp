/* menu_build_main_page - Sets up the main menu: driver profiles, rally, arcade and options, plus a fifth line for a scrolling text page that shows only once it has been unlocked. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006901C;
extern M2C_UNK D_8007FDAC;
extern M2C_UNK D_80083F90;
extern M2C_UNK D_8009B75C;
extern M2C_UNK D_8009B92C;
extern M2C_UNK D_8009CD1C;
extern M2C_UNK D_8009D28C;
extern M2C_UNK D_8009EA1C;
extern M2C_UNK menu_close_main_menu;

void menu_build_main_page(void) {
    menu_stub_before_main_menu();
    menu_init_page(&D_8009B75C, 0, 0, 0, 0, 0, 1, 1, 0);
    menu_add_page_line(&D_8009B75C, 0, 0x4F, &D_8009B92C, 0, 0);
    menu_add_page_line(&D_8009B75C, 0, 0x50, &D_8009CD1C, 0, 1);
    menu_add_page_line(&D_8009B75C, 0, 0x51, menu_get_arcade_page(), 0, 2);
    menu_add_page_line(&D_8009B75C, 0, 0x53, &D_8009D28C, 0, 4);
    if (menu_is_extra_entry_open() & 0xFF) {
        menu_add_page_line(&D_8009B75C, 0, 0x54, &D_8009EA1C, 0, 5);
    }
    menu_set_page_hooks(&D_8009B75C, &D_8007FDAC, &D_80083F90, &D_8006901C, &menu_close_main_menu);
    menu_finish_page(&D_8009B75C, 0);
}

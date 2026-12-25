/* menu_build_options_page - Sets up the options menu: display, sound, records, controllers, language and other lines, plus a last line that appears only when a secret or bonus has been unlocked. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80077790;
extern M2C_UNK D_80082B28;
extern M2C_UNK D_800862C8;
extern M2C_UNK D_8009B58C;
extern M2C_UNK D_8009B75C;
extern M2C_UNK D_8009D28C;
extern M2C_UNK D_8009D45C;
extern M2C_UNK D_8009D9CC;
extern M2C_UNK D_8009DB9C;
extern M2C_UNK D_8009E67C;
extern M2C_UNK D_8009E84C;

void menu_build_options_page(void) {
    menu_init_page(&D_8009D28C, 0, 0x13, 0, &D_8009B75C, 0, 1, 0, 1);
    menu_add_page_line(&D_8009D28C, 0, 0x14, &D_8009D45C, 0, 0);
    menu_add_page_line(&D_8009D28C, 0, 0x15, &D_8009D9CC, 0, 0);
    menu_add_page_line(&D_8009D28C, 0, 0x16, &D_8009DB9C, 0, 0);
    menu_add_page_line(&D_8009D28C, 0, 0x17, &D_8009E67C, 0, 0);
    menu_add_page_line(&D_8009D28C, 0, 0x18, menu_get_controller_choice_page(), 0, 0);
    menu_add_page_line(&D_8009D28C, 0, 0x19, &D_8009B58C, 0, 0);
    menu_add_page_line(&D_8009D28C, 0, 0x131, &D_8009E84C, 0, 0x3E8);
    menu_set_page_hooks(&D_8009D28C, &D_80082B28, &D_800862C8, &D_80077790, 0);
    menu_finish_page(&D_8009D28C, 0);
}

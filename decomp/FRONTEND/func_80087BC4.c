/* menu_build_championship_difficulty_page - Sets up the page that asks for the championship difficulty: novice, intermediate or expert. Expert stays shut until it has been unlocked. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006B3BC;
extern M2C_UNK D_800841E4;
extern M2C_UNK D_80084344;
extern M2C_UNK D_8009CEEC;
extern M2C_UNK D_8009EBEC;
extern M2C_UNK D_8009F4FC;

void menu_build_championship_difficulty_page(void) {
    menu_init_page(&D_8009F4FC, 0, 0x1D, 0, &D_8009CEEC, 0, 1, 0, 1);
    menu_add_page_line(&D_8009F4FC, 0, 0xB9, &D_8009EBEC, &D_80084344, 0);
    menu_add_page_line(&D_8009F4FC, 0, 0xBA, &D_8009EBEC, &D_80084344, 0);
    menu_add_page_line(&D_8009F4FC, 0, 0xBB, &D_8009EBEC, &D_80084344, 0);
    menu_set_page_hooks(&D_8009F4FC, &D_800841E4, 0, &D_8006B3BC, 0);
    menu_finish_page(&D_8009F4FC, 0);
}

/* menu_build_rally_modes_page - Sets up the rally menu, where the player picks one of five kinds of game: championship, two shorter rally modes, time trial or the knock-out challenge. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800772B0;
extern M2C_UNK D_8007FEF0;
extern M2C_UNK D_800840A0;
extern M2C_UNK D_800862C8;
extern M2C_UNK D_8009B75C;
extern M2C_UNK D_8009CD1C;
extern M2C_UNK D_8009CEEC;
extern M2C_UNK D_8009F15C;
extern M2C_UNK D_8009F32C;
extern M2C_UNK D_8009F6CC;
extern M2C_UNK D_8009F89C;

void menu_build_rally_modes_page(void) {
    menu_init_page(&D_8009CD1C, 0, 0x58, 0, &D_8009B75C, 0, 1, 2, 1);
    menu_add_page_line(&D_8009CD1C, 0, 0xC, &D_8009CEEC, 0, 0);
    menu_add_page_line(&D_8009CD1C, 0, 0xD, &D_8009F6CC, 0, 0);
    menu_add_page_line(&D_8009CD1C, 0, 0xF, &D_8009F89C, 0, 0);
    menu_add_page_line(&D_8009CD1C, 0, 0x10, &D_8009F15C, 0, 0);
    menu_add_page_line(&D_8009CD1C, 0, 0x11, &D_8009F32C, 0, 0);
    menu_set_page_hooks(&D_8009CD1C, &D_800840A0, &D_800862C8, &D_800772B0, &D_8007FEF0);
    menu_finish_page(&D_8009CD1C, 0);
}

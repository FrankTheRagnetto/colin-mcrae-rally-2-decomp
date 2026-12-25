/* menu_build_driver_details_page - Sets up the page where a player manages driver profiles from the main menu: load one from a memory card, make a new one, or pick one of up to four already in memory. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007061C;
extern M2C_UNK D_800828C4;
extern M2C_UNK D_80084180;
extern M2C_UNK D_80084554;
extern M2C_UNK D_800845E0;
extern M2C_UNK D_800846A8;
extern M2C_UNK D_800862C8;
extern M2C_UNK D_8009B75C;
extern M2C_UNK D_8009B92C;
extern M2C_UNK D_800A037C;

void menu_build_driver_details_page(void) {
    s32 var_s0;

    menu_init_page(&D_8009B92C, 0, 0xB, 0, &D_8009B75C, 0, 1, 0, 1);
    menu_add_page_line(&D_8009B92C, 0, 0xEB, &D_800A037C, &D_800846A8, -1);
    menu_add_action_line(&D_8009B92C, 0, 0xCF, &D_800845E0, -1);
    var_s0 = 0;
    do {
        menu_add_action_line(&D_8009B92C, 0, -1, &D_80084554, -1);
        var_s0 += 1;
    } while (var_s0 < 4);
    menu_set_page_hooks(&D_8009B92C, &D_800828C4, &D_800862C8, &D_8007061C, &D_80084180);
    menu_finish_page(&D_8009B92C, 0);
}

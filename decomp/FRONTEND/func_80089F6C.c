/* menu_build_cheats_page - Prepares the options page with eight on/off rows, one for each bonus cheat, shown only for those already earned. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_leave_cheats_page;
extern M2C_UNK D_80074F50;
extern M2C_UNK D_80082A2C;
extern M2C_UNK D_80085740;
extern M2C_UNK D_8009D28C;
extern M2C_UNK D_8009E84C;

void menu_build_cheats_page(void) {
    s32 var_s1;

    menu_init_page(&D_8009E84C, 0, 0x131, 0, &D_8009D28C, 0, 1, 0, 1);
    var_s1 = 0;
    do {
        menu_add_value_line(&D_8009E84C, 0, var_s1 + 0x132, 2, 0, 0, 0, &menu_leave_cheats_page, -1);
        var_s1 += 1;
    } while (var_s1 < 8);
    menu_set_page_hooks(&D_8009E84C, &D_80082A2C, 0, &D_80074F50, &D_80085740);
    menu_finish_page(&D_8009E84C, 0);
}

/* menu_build_language_page - Sets up the language page with its three choices. If a language was already chosen, the choices lead back to the options page and that language is switched on; otherwise they lead to the main menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80078BD8;
extern M2C_UNK D_800837C8;
extern M2C_UNK D_80083E08;
extern M2C_UNK D_80085E74;
extern M2C_UNK D_8009B58C;
extern M2C_UNK D_8009B75C;

void menu_build_language_page(void) {
    s32 var_s0;

    menu_init_page(&D_8009B58C, 0, 1, 0, 0, 0, 1, 0, 0);
    menu_add_page_line(&D_8009B58C, 0, 6, &D_8009B75C, 0, 0);
    menu_add_page_line(&D_8009B58C, 0, 7, &D_8009B75C, 0, 1);
    menu_add_page_line(&D_8009B58C, 0, 0xA, &D_8009B75C, 0, 4);
    menu_set_page_hooks(&D_8009B58C, &D_800837C8, &D_80085E74, &D_80078BD8, &D_80083E08);
    menu_finish_page(&D_8009B58C, 0);
    if ((text_get_language() & 0xFF) != 6) {
        var_s0 = 0;
        menu_set_parent_page(&D_8009B58C, menu_get_options_page());
        if (M2C_FIELD(&D_8009B58C, s8 *, 6) > 0) {
            do {
                menu_set_line_next_page(&D_8009B58C, var_s0, menu_get_options_page());
                var_s0 += 1;
            } while (var_s0 < M2C_FIELD(&D_8009B58C, s8 *, 6));
        }
        text_select_language(text_get_language() & 0xFF);
    }
}

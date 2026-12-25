/* menu_close_language - When the player confirms a language, stores it, switches all the texts to it and sets speed to miles per hour for the first language, kilometres per hour for the others. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_80098844;
s32 text_get_language(void);
void menu_set_parent_page(void *, s32);
void menu_load_difficulty_names(void);
s32 menu_get_options_page(void);

void menu_close_language(void *arg0, u8 arg1) {
    s32 i;

    if (arg1 == 0) {
        menu_set_parent_page(arg0, menu_get_options_page());
        for (i = 0; i < M2C_FIELD(arg0, s8 *, 6); i++) {
            menu_set_line_next_page(arg0, i, menu_get_options_page());
        }
        text_set_language(M2C_FIELD(arg0, u8 *, 7));
        text_select_language(M2C_FIELD(arg0, s8 *, 7));
        if ((text_get_language() & 0xFF) == 0) {
            menu_set_speed_in_mph(1);
        } else {
            menu_set_speed_in_mph(0);
        }
        menu_load_difficulty_names();
        menu_measure_all_rows();
    }
    D_80098844 = 0;
}

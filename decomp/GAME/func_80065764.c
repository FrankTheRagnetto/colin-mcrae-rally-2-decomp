/* menu_build_race_display - Builds the pause page that chooses what is shown over the race: times, clock panel, speedometer style, progress readout and co-driver signs. Fewer choices in split screen; no co-driver line in arcade. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D937C[];
extern s32 D_800D9C8C[];
extern void menu_reset_race_display();
extern void menu_draw_race_display();
extern void menu_open_race_display();
extern void menu_apply_race_display();
extern void menu_close_race_display();

void menu_build_race_display(void) {
    menu_init_page(D_800D9C8C, 0, 0, 0, D_800D937C, 0, 1, 0, 1);
    if ((race_is_arcade() & 0xFF) || (race_is_time_trial() & 0xFF)) {
        menu_add_value_line(D_800D9C8C, 0, 0x30, 2, 0, 0, 0, 0, 0);
    } else {
        menu_add_value_line(D_800D9C8C, 0, 0x64, 2, 0, 0, 0, 0, 0);
    }
    menu_add_value_line(D_800D9C8C, 0, 0x65, 2, 0, 0, 0, 0, 1);
    if (gfx_is_split_screen() & 0xFF) {
        menu_add_value_line(D_800D9C8C, 0, 0x66, 2, 0, 0, 0, 0, 2);
    } else {
        menu_add_value_line(D_800D9C8C, 0, 0x66, 4, 0, 0, 0, 0, 2);
    }
    menu_add_value_line(D_800D9C8C, 0, 0x67, 2, 0, 0, 0, 0, 3);
    if (race_has_codriver() & 0xFF) {
        if (gfx_is_split_screen() & 0xFF) {
            menu_add_value_line(D_800D9C8C, 0, 0x68, 2, 0, 0, 0, 0, 4);
        } else {
            menu_add_value_line(D_800D9C8C, 0, 0x68, 3, 0, 0, 0, 0, 4);
        }
    }
    menu_add_action_line(D_800D9C8C, 0, 0x62, menu_reset_race_display, 5);
    menu_add_page_line(D_800D9C8C, 0, 0x3B, D_800D937C, 0, 6);
    menu_set_page_hooks(D_800D9C8C, menu_open_race_display, menu_apply_race_display, menu_draw_race_display, menu_close_race_display);
    menu_finish_page(D_800D9C8C, 0);
}

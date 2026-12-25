/* menu_enter - Starts the whole menu part of the game: picture, fonts, sound and menus; the first time it also sets everything to standard, later it brings back the choices made before. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80090EF8;
extern s8 D_80090EF9;

void menu_enter(s32 arg0, u8 arg1) {
    s32 temp_s0;

    D_80090EF8 = 1;
    D_80090EF9 = 0;
    race_set_duel_rules_on(0);
    race_set_catch_up_help(0);
    if (menu_is_first_opening() & 0xFF) {
        if (menu_always_allow() & 0xFF) {
            pad_detect_all(2);
            temp_s0 = menu_stub_always_no();
            if (menu_open_screen(1) & 0xFF) {
                snd_reset_menu_sound_base();
                if ((text_register_menu_fonts() & 0xFF) && (text_load_menu_texts() & 0xFF)) {
                    race_reset_setup();
                    save_reset_all_profiles();
                    menu_reset_title_slides();
                    menu_build_all_pages((temp_s0 & 0xFF) == 0, 1);
                    snd_set_up_menu_sounds();
                    menu_set_first_opening(0);
                    car_clear_carried_state();
                    car_clear_player_setups();
                    snd_start_menu_music();
                    sys_request_state_change(arg0, arg1, 0, 2);
                    menu_restart_wait_clock();
                    menu_stub_on_close();
                    return;
                }
            }
        }
        goto block_12;
    }
    if (sys_is_attract_demo() & 0xFF) {
        menu_restore_choices_after_demo();
        sys_set_attract_demo(0);
    }
    menu_stub_on_reopen();
    if (menu_open_screen(0) & 0xFF) {
        snd_reset_menu_sound_base();
        if ((text_register_menu_fonts() & 0xFF) && (text_load_menu_texts() & 0xFF)) {
            menu_reset_title_slides();
            menu_build_all_pages(0, 0);
            snd_set_up_menu_sounds();
            save_store_profiles_after_race();
            save_detach_used_profiles();
            car_clear_carried_state();
            car_clear_player_setups();
            snd_start_menu_music();
            menu_restart_wait_clock();
            sys_request_state_change(arg0, arg1, 1, 2);
            menu_stub_on_close();
            return;
        }
    }
block_12:
    menu_stub_end_of_close();
}

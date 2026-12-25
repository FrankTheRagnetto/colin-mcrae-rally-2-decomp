/* menu_start_new_profile - Starts a new driver profile for the current player: clears a place for it and opens the name entry, first the short name, then the longer one, then the car choice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80054B6C;
extern s8 D_80098834;
extern u8 D_8009B588;

void menu_start_new_profile(s32 arg0) {
    s32 temp_s2;
    s32 temp_v1;
    s32 var_v0;

    D_80098834 = 1;
    temp_v1 = race_get_game_mode() & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 4:
        var_v0 = menu_get_challenge_gearbox_page();
        break;
    case 5:
        var_v0 = menu_get_arcade_champ_car_page();
        break;
    case 6:
        var_v0 = menu_get_arcade_race_car_page();
        break;
    case 7:
        var_v0 = menu_get_arcade_trial_car_page();
        break;
    default:
        var_v0 = menu_get_car_page();
        break;
    }
    menu_set_edited_player((race_get_player_count() & 0xFF) - D_8009B588);
    save_assign_profile_slot((race_get_player_count() & 0xFF) - D_8009B588, -1);
    save_reset_player_profile((race_get_player_count() & 0xFF) - D_8009B588);
    race_enter_human_player((race_get_player_count() - D_8009B588) & 0xFF, 0);
    menu_set_parent_page(menu_get_driver_initials_page(), arg0);
    menu_set_page_after_name(menu_get_driver_name_page());
    menu_set_page_after_profile_setup(var_v0);
    temp_s2 = text_get_string(0xC5);
    sprintf(&D_80054B6C, temp_s2, ((race_get_player_count() & 0xFF) - D_8009B588) + 1);
    menu_set_name_entry_heading(&D_80054B6C);
    D_8009B588 -= 1;
    menu_set_parent_page(var_v0, arg0);
    menu_request_page(menu_get_driver_initials_page());
}

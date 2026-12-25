/* menu_pick_loaded_driver - Signs in a player with a driver profile that is already loaded, then opens the car choice for the current kind of game. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009B588;

void menu_pick_loaded_driver(void *arg0) {
    s32 temp_s0;
    s32 temp_v1;
    s32 var_v0;

    temp_s0 = save_find_free_profile(M2C_FIELD(arg0, s8 *, 7) - 3);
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
    save_assign_profile_slot((race_get_player_count() & 0xFF) - D_8009B588, temp_s0);
    race_enter_human_player((race_get_player_count() - D_8009B588) & 0xFF, 0);
    D_8009B588 -= 1;
    menu_set_parent_page(var_v0, arg0);
    menu_request_page(var_v0);
}

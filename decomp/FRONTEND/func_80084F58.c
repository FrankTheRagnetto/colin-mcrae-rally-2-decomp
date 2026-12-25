/* menu_confirm_arcade_race_rules - Stores the settings of a race against rivals: number of laps, then number of rival cars for one player, or no rivals and the catch-up switch for two players. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_confirm_arcade_race_rules(void *arg0) {
    u8 var_a0;

    race_set_lap_count((M2C_FIELD(arg0, u8 *, 0x1B) + 1) & 0xFF);
    race_set_saved_laps(M2C_FIELD(arg0, u8 *, 0x1B) + 1);
    if ((race_get_player_count() & 0xFF) == 2) {
        race_set_rival_count(0);
        var_a0 = M2C_FIELD(arg0, u8 *, 0x2F);
    } else {
        race_set_rival_count((M2C_FIELD(arg0, u8 *, 0x2F) + 1) & 0xFF);
        race_set_saved_rival_count(M2C_FIELD(arg0, u8 *, 0x2F) + 1);
        var_a0 = 0;
    }
    race_set_catch_up_help(var_a0);
    menu_request_page(menu_get_start_race_page());
}

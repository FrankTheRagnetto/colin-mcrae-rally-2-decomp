/* menu_start_single_arcade - After the difficulty is picked for an arcade race, sets one player and five opponents and points the driver page back to the difficulty page. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_start_single_arcade(void) {
    s32 temp_s0;

    race_set_player_count(1);
    race_set_rival_count(5);
    menu_set_players_left(1);
    race_set_taking_turns(0);
    temp_s0 = menu_get_driver_select_page();
    menu_set_parent_page(temp_s0, menu_get_arcade_champ_level_page());
    menu_set_driver_return_page(menu_get_arcade_champ_level_page());
}

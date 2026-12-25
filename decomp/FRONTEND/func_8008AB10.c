/* menu_choose_arcade_time_trial - Starts the arcade time trial set-up: one player, no turns, then opens the page to pick a driver. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_choose_arcade_time_trial(s32 arg0) {
    race_set_player_count(1);
    menu_set_players_left(race_get_player_count() & 0xFF);
    race_set_taking_turns(0);
    menu_set_parent_page(menu_get_driver_select_page(), arg0);
    menu_set_driver_return_page(arg0);
    menu_request_page(menu_get_driver_select_page());
}

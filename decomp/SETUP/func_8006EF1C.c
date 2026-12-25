/* menu_service_back_to_previous_player - When Back is pressed in the service area and players take turns there, returns to the player before; for the first player nothing happens. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_service_back_to_previous_player(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_s1;
    s32 var_s0;

    temp_a1 = arg1 & 0xFF;
    if (temp_a1 != 0) {
        temp_s1 = menu_service_get_state_machine();
        var_s0 = menu_get_service_players_left() + 1;
        if ((race_get_player_count() & 0xFF) < var_s0) {
            var_s0 = race_get_player_count() & 0xFF;
        } else {
            sys_request_state_change(temp_s1, 0, 1, 2);
        }
        menu_set_service_players_left(var_s0);
    }
}

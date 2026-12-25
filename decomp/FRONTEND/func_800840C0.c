/* menu_close_arcade_modes - When an arcade game is picked, stores which one it is, sets one player for the third, and starts from the first rally and stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_close_arcade_modes(void *arg0, s32 arg1) {
    s32 temp_a1;
    s8 temp_a0;

    temp_a1 = arg1 & 0xFF;
    if (temp_a1 == 0) {
        race_set_taking_turns(0);
        temp_a0 = M2C_FIELD(arg0, s8 *, 7);
        switch (temp_a0) {                          /* irregular */
        case 0:
            race_set_game_mode(5);
            break;
        case 1:
            race_set_game_mode(6);
            break;
        case 2:
            race_set_game_mode(7);
            race_set_player_count(1);
            menu_set_players_left(race_get_player_count() & 0xFF);
            race_set_taking_turns(0);
            break;
        }
        trk_set_rally(0);
        trk_set_stage(0);
    }
}

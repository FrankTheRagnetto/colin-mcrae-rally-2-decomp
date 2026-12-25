/* race_get_ranked_driver_name - Finds which driver holds a given place, in the ranking at a timing point or in a two-car duel, and writes that name in capitals. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern u8 D_80054B6C[];
extern u8 D_8005B8CC[];
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
void *race_get_player_driver_name(u8);
void *race_get_rival_driver_name(s32);
void *race_get_rival_short_name(s32);
void text_to_uppercase(u8 *);
void sprintf(u8 *, void *);
u8 race_get_current_turn(void);
s32 race_get_player_position_at_split(s32, s32);
s32 race_get_competitor_at_split(s32, s32);
s32 race_get_car_position(s32);
s32 race_get_car_at_position(s32);
s32 race_get_knockout_match_driver(s32);
s32 race_get_head_to_head_driver(u8, s32);
void race_get_ranked_driver_name(s32 arg0, s32 arg1, u8 arg2, u8 arg3) {
    s32 i, n, t;
    u8 found;
    sprintf(D_80054B6C, D_8005B8CC);
    if (arg3) n = race_get_competitor_at_split(arg0, arg1);
    else { t = race_get_car_at_position(arg0); n = race_get_head_to_head_driver(race_get_current_turn(), t); }
    found = 0;
    if (n == -1) {
        sprintf(D_80054B6C, D_8005B8CC);
        return;
    }
    i = 0;
    while (1) {
        s32 x;
        if (i >= race_get_player_count()) goto done;
        if (arg3) x = race_get_player_position_at_split(i, arg1);
        else x = race_get_car_position(i);
        if (x != arg0) { i++; continue; }
        break;
    }
    found = 1;
done:
    if (found) {
        if (race_get_game_mode() != 4) sprintf(D_80054B6C, race_get_player_driver_name(i));
        else sprintf(D_80054B6C, race_get_player_driver_name(race_get_knockout_match_driver(n)));
    } else if (race_get_game_mode() != 4) {
        if (arg2) sprintf(D_80054B6C, race_get_rival_short_name(n));
        else sprintf(D_80054B6C, race_get_rival_driver_name(n));
    } else {
        if (arg2) sprintf(D_80054B6C, race_get_rival_short_name(race_get_knockout_match_driver(n)));
        else sprintf(D_80054B6C, race_get_rival_driver_name(race_get_knockout_match_driver(n)));
    }
    text_to_uppercase(D_80054B6C);
}

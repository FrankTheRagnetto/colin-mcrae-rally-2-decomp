/* race_get_head_to_head_index - Tells which pair of a two-car stage is on the road: the match number in the knockout, otherwise the turn being played. */
typedef unsigned char u8; typedef int s32;
extern s32 D_800FDA48;
s32 race_get_game_mode(void);
u8 race_get_current_turn(void);

s32 race_get_head_to_head_index(void) {
    if ((u8)race_get_game_mode() == 4) {
        return D_800FDA48;
    }
    return race_get_current_turn();
}

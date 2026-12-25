/* gfx_is_split_screen - Tells whether the screen is shared by two players racing at the same time. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 race_get_view_count(void);
u8 race_is_knockout_human_duel(void);

s32 gfx_is_split_screen(void) {
    if ((race_get_view_count() >= 2 && !race_is_taking_turns() && race_get_game_mode() != 4) || race_is_knockout_human_duel()) {
        return 1;
    }
    return 0;
}

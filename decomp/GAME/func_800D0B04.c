/* gfx_get_own_view_mask - Gives the mark that makes something appear only in its own player's view, such as parts seen from inside the car. */
typedef unsigned char u8; typedef int s32;
u8 race_get_game_mode(void);
u8 race_is_ghost_enabled(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_time_trial(void);

static inline u8 check(s32 a, s32 k) {
    if (race_is_time_trial() && race_is_ghost_enabled()) {
        return 1;
    }
    if (race_get_game_mode() == 0 || race_get_game_mode() == 1 || race_get_game_mode() == 2 || race_get_game_mode() == 3) {
        if (a != k && !race_is_head_to_head_stage()) {
            return 0;
        }
    }
    return 1;
}

u8 gfx_get_own_view_mask(u8 arg0, s32 arg1) {
    u8 n = 0;

    if (arg0) {
        if (arg1 == 0 && check(arg1, 0)) {
            n += 1;
        }
        if (arg1 == 1 && check(arg1, 1)) {
            n += 2;
        }
    }
    return n;
}

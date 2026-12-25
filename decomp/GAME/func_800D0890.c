/* gfx_get_car_view_mask - Decides in which players' halves of the screen a car or its parts are drawn: both, only the other player's, or none. */
typedef unsigned char u8; typedef int s32;
u8 race_get_game_mode(void);
u8 race_is_ghost_enabled(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_time_trial(void);

static inline u8 can_use(s32 who, s32 n) {
    if (race_is_time_trial() && race_is_ghost_enabled()) {
        return 1;
    }
    if (race_get_game_mode() == 0 || race_get_game_mode() == 1 || race_get_game_mode() == 2 || race_get_game_mode() == 3) {
        if (who == n) {
            return 1;
        }
        if (race_is_head_to_head_stage()) {
            return 1;
        }
        return 0;
    }
    return 1;
}

u8 gfx_get_car_view_mask(u8 arg0, s32 arg1) {
    u8 ret = 0;

if (arg0) { if (can_use(arg1, 0)) { ret += 1; } if (can_use(arg1, 1)) { ret += 2; } } else { if (arg1 == 0) { if (can_use(arg1, 1)) { ret += 2; } } else { if (can_use(arg1, 0)) { ret += 1; } } } return ret; }
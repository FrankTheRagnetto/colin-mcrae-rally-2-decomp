/* gfx_is_split_side_by_side - Tells whether two players share the screen with their views side by side. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 gfx_is_split_stacked(void);
u8 race_get_view_count(void);
u8 race_is_knockout_human_duel(void);

static inline u8 chk(void) {
    if (race_get_view_count() < 2 || race_is_taking_turns() || race_get_game_mode() == 4) {
        if (race_is_knockout_human_duel() == 0) return 0;
    }
    return 1;
}

s32 gfx_is_split_side_by_side(void) {
    if (chk() && !gfx_is_split_stacked()) return 1; return 0;
}


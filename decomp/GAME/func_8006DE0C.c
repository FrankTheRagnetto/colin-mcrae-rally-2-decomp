/* race_leave_results_screen - Leaves the end-of-stage screen: keeps each player's results, stops the replays and the ghost, and moves everyone on; in the knock-out it either leaves the race or gets ready for another match. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u32 *race_get_knockout_bracket();
u8 race_get_view_count();
u8 race_is_time_trial();
u8 race_is_ghost_enabled();
u8 race_get_game_mode();
extern s8 D_800D6BC0;
extern s8 D_800D6BC1;
extern u8 *D_800DA2CC;
extern s32 D_800DA320[];
void sys_request_state_change(u8 *, u8, s32, s32);

void race_leave_results_screen(void) {
    s32 i;

    for (i = 0; i < race_get_view_count(); i++) {
        car_save_damage_for_next_stage(i);
    }
    for (i = 0; i < *D_800DA2CC; i++) {
        sys_request_state_change(D_800DA2CC, i, 0, 2);
        replay_stop_playback(D_800DA320[i]);
    }
    if (race_is_time_trial() && race_is_ghost_enabled()) {
        ai_stop_ghost();
    }
    if (race_get_game_mode() == 4) {
        if ((*race_get_knockout_bracket() >> 0x17) & 1) {
            D_800D6BC1 = 1;
        } else {
            race_set_knockout_rerun();
            D_800D6BC0 = 1;
        }
    }
}

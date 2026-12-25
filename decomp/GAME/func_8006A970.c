/* replay_prepare_recordings - Gets a recording ready for each car before the start: an empty one for a player, a ready-made one for a computer opponent in head-to-head, the final scene after the championship, and the ghost in time trials. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
extern u8 D_80054B6C[], D_8005B018[], D_8005B028[];
extern s32 D_800DA280;
extern s32 D_800DA320[];
void sys_fill_memory(void *, s32, s32);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 race_is_ghost_enabled(void);
s8 ai_get_computer_driver(u8);
u8 race_get_view_count(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_is_time_trial(void);
u8 race_is_championship_finale(void);
void sprintf();
void ai_prepare_ghost_recording(u8 *);
s8 car_get_pad_port(s32);
s32 replay_create_recording(s32, s32, s32);
s32 replay_load_recording(u8 *);
s32 replay_get_stage_recording(s32);
void replay_link_recording(s32, u8);
s32 race_get_first_lane_car(void);
s32 trk_get_stage_folder(void);
s32 trk_get_stage_path(void);

void replay_prepare_recordings(void) {
    u8 used[2];
    s32 n, i;
    u8 solo;

    n = race_get_view_count();
    sys_fill_memory(used, 0, 2);
    solo = 0;
    if (race_get_game_mode() == 4 || race_is_super_special_stage()) solo = 1;
    D_800DA320[1] = 0;
    D_800DA320[0] = 0;
    if (race_is_championship_finale()) {
        sprintf(D_80054B6C, D_8005B018, trk_get_stage_folder());
        D_800DA320[0] = replay_load_recording(D_80054B6C);
        return;
    }
    if (!race_is_time_trial()) {
        for (i = 0; i < 2; i++) {
            if (race_is_super_special_stage() && race_is_taking_turns()) {
                if (i == 0) {
                    D_800DA320[0] = replay_create_recording(1, 0xEA6, 0);
                } else {
                    D_800DA320[1] = replay_get_stage_recording(race_get_first_lane_car() == 0);
                    replay_link_recording(D_800DA320[1], 1);
                }
                if (i == 1) return;
            }
        }
        for (i = 0; i < 2; i++) {
            if ((race_get_game_mode() == 4 && car_get_pad_port(i) == -1) || (race_is_super_special_stage() && ai_get_computer_driver(i) != -1)) {
                if (i == 0) { if (race_get_first_lane_car() == 0) D_800DA280 = 0; else D_800DA280 = 1; }
                else { if (race_get_first_lane_car() == 0) D_800DA280 = 1; else D_800DA280 = 0; }

                D_800DA320[i] = replay_get_stage_recording(D_800DA280);
                replay_link_recording(D_800DA320[i], 1);
                used[i] = 1;
            }
        }
    }
    for (i = 0; i < n; i++) {
        if (used[i] == 0) {
            if (race_is_time_trial() && race_is_ghost_enabled() && race_is_arcade()) {
                if (n == 1) D_800DA320[i] = replay_create_recording(1, 0x1194, 1);
                else D_800DA320[i] = replay_create_recording(1, 0xEA6, 1);
            } else {
                if (n == 1) { if (solo) D_800DA320[i] = replay_create_recording(1, 0xEA6, 0); else D_800DA320[i] = replay_create_recording(1, 0x1194, 0); }
                else D_800DA320[i] = replay_create_recording(1, 0xEA6, 0);
            }
        }
    }
    if (race_is_time_trial() && race_is_ghost_enabled()) {
        sprintf(D_80054B6C, D_8005B028, trk_get_stage_path());
        ai_prepare_ghost_recording(D_80054B6C);
    }
}

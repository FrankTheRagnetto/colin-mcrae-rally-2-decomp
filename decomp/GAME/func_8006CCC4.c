/* race_restart_in_place - Gets the same stage ready to be driven again without reloading it: puts back cars, roadside objects and cameras, stops the recordings and clears the restart request. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
extern u8 D_800D6BC0;
extern void *D_800DA320[];
u8 race_get_game_mode(void);
u8 race_is_ghost_enabled(void);
u8 race_get_view_count(void);
u8 race_is_super_special_stage(void);
u8 race_has_rival_cars(void);
u8 race_is_time_trial(void);
void sys_request_state_change(void *, u8, u8, s32);
void cam_snap_to_car(u8);
void cam_reset_draw_distance(s32);
void ai_swap_ghost_recording(void **, s32, s32);
s16 car_get_count(void);
void car_stub_on_restart(s32);
void replay_stop_recording(void *);
void replay_stop_playback(void *);
void car_reset_for_new_run(s32, s32, s32);
void hud_reset_race_info(u8);

void race_restart_in_place(u8 *arg0, u8 arg1, u8 arg2) {
    s32 i;
    s32 n;

    snd_reset_codriver();
    trk_reset_start_lights();
    trk_reset_all_route_progress();
    if (race_has_rival_cars() || race_is_super_special_stage()) {
        if (race_get_game_mode() == 4)
            race_place_starting_grid(0);
        else
            race_place_starting_grid(1);
    }
    car_reset_for_new_run(0, car_get_count(), 0);
    trk_set_cars_start_route_point();
    if (arg2) {
        for (i = 0; i < *arg0; i++) {
            sys_request_state_change(arg0, i, 4, 2);
            cam_snap_to_car(i);
            cam_reset_draw_distance(i);
        }
    }
    if (race_get_view_count() >= 2) {
        gfx_set_race_view_distances(1);
        sys_skip_next_drawing();
    }
    race_generate_rival_times(0);
    race_reset_all_progress(1);
    hud_reset_race_info(D_800D6BC0);
    gfx_clear_skid_marks();
    for (i = 0; i < car_get_count(); i++)
        car_stub_on_restart(i);
    trk_reset_knocked_objects();
    if (race_has_rival_cars())
        ai_launch_rivals(1);
    race_reset_timing();
    n = (race_get_game_mode() == 4 || race_is_super_special_stage()) ? 2 : race_get_view_count();
    for (i = 0; i < n; i++) {
        replay_stop_playback(D_800DA320[i]);
        replay_stop_recording(D_800DA320[i]);
    }
    if (race_is_time_trial() && race_is_ghost_enabled())
        ai_stop_ghost();
    if (race_is_time_trial() && race_is_ghost_enabled()) {
        for (i = 0; i < race_get_view_count(); i++)
            ai_swap_ghost_recording(&D_800DA320[i], i, i + arg1);
    }
    pad_enable_vibration();
    if (race_get_game_mode() != 4) {
        save_note_new_records();
        race_reset_turn();
    }
    snd_stop_music_on_restart();
    D_800D6BC0 = 0;
}

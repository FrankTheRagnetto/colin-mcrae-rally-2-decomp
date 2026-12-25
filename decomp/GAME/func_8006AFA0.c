/* race_run_tick - Runs one thirtieth of a second of the race: works out who controls each car, moves the cars, updates clock, cameras and sounds, then prepares the wheels, dust and fades for drawing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 type; u8 p[7]; } Pl;
typedef struct { u8 n; Pl *pl; } Setup;
typedef struct {
    u8 p0[0x38];
    u8 kind;
} Rep;
typedef struct {
    u8 p0[0xB1E];
    u8 fB1E;
} Phys;
extern u8 D_800D6BC5;
extern s32 D_800D6BC8, D_800DA284, D_800DA288, D_800DA28C, D_800DA290, D_800DA294, D_800DA298, D_800DA2B0;
extern s16 D_800DA29C;
extern u8 D_800DA29E;
extern u8 D_800DA2D8[];
extern u8 D_800DA2E6;
extern Rep *D_800DA320[];
extern void *D_800DAD94[];
u8 race_get_game_mode(void);
u8 sys_is_attract_demo(void);
u8 race_is_ghost_enabled(void);
u8 race_get_view_count(void);
u8 race_is_against_stage_times(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_has_rival_cars(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_time_trial(void);
u8 race_is_championship_finale(void);
void snd_silence_all_voices(void);
void pad_update_all(void);
s32 pad_get_any_buttons_held(void);
void sys_request_state_change(Setup *, u8, u8, s32);
void gfx_update_particles(void *);
u8 input_check_pause_request(s32);
void race_pause(void);
u8 race_is_paused(void);
void replay_handle_camera_buttons(s32);
void race_request_exit(void);
u8 replay_is_playing(u8);
u8 replay_is_recording(u8);
u8 race_get_current_turn(void);
s32 race_get_player_setup(void);
Setup *race_get_state_table(void);
void race_update_clock(void);
void cam_update_player_view(u8);
void cam_apply_to_scene(u8, s32);
void cam_pick_trackside_spot(u8);
s32 cam_get_view_kind(u8);
u8 cam_get_watched_car(u8);
void race_play_countdown_calls(s32);
void snd_update_codriver_calls(s32);
void gfx_update_screen_fade(u8, u8);
void gfx_set_fade_darkness(u8, s32, u8);
u8 gfx_is_fading(u8);
void ai_start_ghost(s16, s16);
void ai_stop_ghost(void);
void ai_swap_ghost_recording(Rep **, s32, s8);
void ai_mark_new_ghost(s8);
u8 ai_is_ghost_running(void);
void car_read_controls(s32);
void car_hold_on_start_line(s32);
void car_brake_to_stop(s32);
void car_brake_to_stop_steerable(s32);
void car_run_physics_step(void);
void ai_slow_recorded_rival(void);
void car_place_wheels(void *);
Phys *car_get(u8);
s16 car_get_count(void);
s32 car_get_active_list(void);
void gfx_track_wheel_contacts(s32);
void gfx_spawn_car_dust_and_smoke(s32);
void menu_update_race_end_menu(void);
void hud_update_race_info(s32, s32);
u8 gfx_is_split_screen(void);
void replay_start_recording(Rep *, s32, s32);
void replay_stop_recording(Rep *);
void replay_stop_playback(Rep *);
void gfx_update_car_shadows_and_lights(s32, s16);
void trk_update_start_lights(void);
void snd_mute_engines(void);
void snd_update_player_engine(s32, s32);
void snd_update_effect_volumes(s32, s32);
void snd_stop_effects(void);
void snd_mute_tyre_sounds(void);
void snd_update_tyre_sounds(s32, s32);
void hud_update_speed_and_revs(s32);
void race_update_checkpoints(void);
u8 race_is_lap_completed_now(s32);
u8 race_has_car_finished(s32);
void race_record_split_times(s32);
void trk_locate_cars_on_route(void);
void gfx_advance_skid_marks(s32);
void trk_update_route_weather(void);
void ai_drive_finished_player_car(s32, s32);
u8 race_is_new_best_lap(s32);
void snd_update_rival_engines(void);

static inline s32 one2(void) { if (race_get_view_count() == 1 && race_is_super_special_stage() && race_get_game_mode() != 3) return 1; return 0; }
void race_run_tick(u8 mode, u8 run) {
    u8 hold = 0;
    s32 n = race_get_view_count();
    s32 off;

    D_800D6BC8 = 1;
    for (D_800DA284 = 0; D_800DA284 < D_800D6BC8; D_800DA284++) {
        pad_update_all();
        D_800DA2B0++;
        if (run && mode == 8) menu_update_race_end_menu();
        for (D_800DA290 = 0; D_800DA290 < car_get_count(); D_800DA290++) {
            if (D_800DA290 < race_get_view_count()) {
                D_800DA29E = race_get_state_table()->pl[D_800DA290].type;
                if (replay_is_playing(D_800DA290)) D_800DA29E = D_800DA320[D_800DA290]->kind;
            } else if (race_get_state_table()->pl[0].type >= 6) {
                D_800DA29E = 6;
                if (race_is_time_trial() && race_is_ghost_enabled()) {
                    if (!ai_is_ghost_running()) D_800DA29E = 7;
                } else if (race_is_head_to_head_stage() && race_has_car_finished(D_800DA290)) {
                    D_800DA29E = 7;
                }
            } else {
                D_800DA29E = 5;
            }
            switch (D_800DA29E) {
            case 3:
            case 5:
                D_800D6BC5 = 0;
                car_hold_on_start_line(D_800DA290);
                break;
            case 8:
                if (race_has_rival_cars()) {
                    if (D_800DA290 < n && !replay_is_playing(D_800DA290)) ai_drive_finished_player_car(D_800DA290, 0);
                    else if (!replay_is_playing(D_800DA290)) {
                        car_brake_to_stop(D_800DA290);
                    } else if (!hold) {
                        car_read_controls(D_800DA290);
                    }
                } else {
                    if (!replay_is_playing(D_800DA290)) {
                        car_brake_to_stop(D_800DA290);
                    } else if (!hold) {
                        car_read_controls(D_800DA290);
                    }
                }
                break;
            case 6:
                if (!hold) car_read_controls(D_800DA290);
                break;
            case 7:
                if (race_has_rival_cars()) {
                    if (D_800DA290 < n) ai_drive_finished_player_car(D_800DA290, 0);
                    else car_read_controls(D_800DA290);
                } else if (D_800DA2D8[D_800DA290] && (replay_is_recording(D_800DA290) || replay_is_playing(D_800DA290))) {
                    car_brake_to_stop_steerable(D_800DA290);
                } else {
                    car_brake_to_stop(D_800DA290);
                }
                break;
            }
            if (D_800DA290 < n) {
                hud_update_speed_and_revs(D_800DA290);
                if (D_800DA29E == 3 || D_800DA29E == 5) hud_update_race_info(D_800DA290, 1);
                else if (D_800DA29E == 6 || D_800DA29E == 7) hud_update_race_info(D_800DA290, 0);
                if (mode == 6 || mode == 7) snd_update_codriver_calls(D_800DA290);
                else if (mode == 5) race_play_countdown_calls(D_800DA290);
                if ((D_800DA29E == 6 || D_800DA29E == 3 || D_800DA29E == 5) && input_check_pause_request(D_800DA290)
                    && !replay_is_playing(D_800DA290) && !gfx_is_fading(D_800DA290)) {
                    race_pause();
                    snd_mute_engines();
                    snd_mute_tyre_sounds();
                    snd_stop_effects();
                }
            }
        }
        if (sys_is_attract_demo() && race_get_state_table()->pl[0].type == 10 && pad_get_any_buttons_held()) {
            replay_stop_playback(D_800DA320[0]);
            for (D_800DA28C = 0; D_800DA28C < race_get_state_table()->n; D_800DA28C++) {
                sys_request_state_change(race_get_state_table(), D_800DA28C, 1, 3);
            }
            race_request_exit();
        }
        for (D_800DA288 = 0; D_800DA288 < n; D_800DA288++) {
            if (run) replay_handle_camera_buttons(D_800DA288);
            if (cam_get_view_kind(D_800DA288) == 7) cam_pick_trackside_spot(D_800DA288);
        }
        car_run_physics_step();
        trk_update_start_lights();
        for (D_800DA288 = 0; D_800DA288 < car_get_count(); D_800DA288++) gfx_update_screen_fade(D_800DA288, 0);
        trk_locate_cars_on_route();
        race_update_checkpoints();
        race_update_clock();
        if (race_is_against_stage_times()) race_record_split_times(race_get_player_setup() == 4 ? race_get_current_turn() : 0);
        trk_update_route_weather();
        for (D_800DA288 = 0; D_800DA288 < n; D_800DA288++) {
            if (!car_get(cam_get_watched_car(D_800DA288))->fB1E || race_is_championship_finale()) cam_update_player_view(D_800DA288);
        }
        ai_slow_recorded_rival();
        if (race_is_arcade() && race_is_time_trial() && race_is_ghost_enabled() && race_is_lap_completed_now(0)) {
            replay_stop_playback(D_800DA320[0]);
            replay_stop_recording(D_800DA320[0]);
            ai_stop_ghost();
            if (race_is_new_best_lap(0)) {
                ai_mark_new_ghost(0);
                ai_swap_ghost_recording(D_800DA320, 0, 0);
            }
            replay_start_recording(D_800DA320[0], 0, 0);
            ai_start_ghost(0, 0);
        }
        if (!race_is_paused() && !(mode < 5)) {
            if (race_is_championship_finale() && !replay_is_playing(0)) {
                if (!D_800DA2E6) {
                    snd_silence_all_voices();
                    D_800DA2E6 = 1;
                }
            } else {
                off = one2();
                for (D_800DA288 = 0; D_800DA288 < race_get_view_count() + off; D_800DA288++) {
                    if (off == 1) {
                        snd_update_player_engine(D_800DA288, 0);
                        snd_update_tyre_sounds(D_800DA288, 0);
                        snd_update_effect_volumes(D_800DA288, 0);
                    } else {
                        snd_update_player_engine(D_800DA288, D_800DA288);
                        snd_update_tyre_sounds(D_800DA288, D_800DA288);
                        snd_update_effect_volumes(D_800DA288, D_800DA288);
                    }
                }
            }
            if ((race_get_game_mode() == 5 || race_get_game_mode() == 6) && race_get_view_count() == 1) snd_update_rival_engines();
        }
        if (!run) {
            for (D_800DA288 = 0; D_800DA288 < race_get_view_count(); D_800DA288++) {}
        }
    }
    D_800DA294 = 0x10000;
    for (D_800DA288 = 0; D_800DA288 < race_get_view_count(); D_800DA288++) cam_apply_to_scene(D_800DA288, D_800DA294);
    for (D_800DA288 = 0; D_800DA288 < race_get_view_count(); D_800DA288++) car_place_wheels(D_800DAD94[D_800DA288]);
    D_800DA298 = car_get_active_list();
    D_800DA29C = car_get_count();
    gfx_update_car_shadows_and_lights(D_800DA298, D_800DA29C);
    for (D_800DA288 = 0; D_800DA288 < car_get_count(); D_800DA288++) gfx_set_fade_darkness(D_800DA288, D_800DA294, 0);
    if (!race_is_paused()) {
        D_800DA29C = car_get_count();
        for (D_800DA28C = 0; D_800DA28C < D_800DA29C; D_800DA28C++) {
            gfx_advance_skid_marks(D_800DA28C);
            gfx_track_wheel_contacts(D_800DA28C);
        }
    }
    if (!race_is_paused() && !race_has_rival_cars() && !gfx_is_split_screen()) {
        gfx_track_wheel_contacts(0);
        gfx_spawn_car_dust_and_smoke(0);
    }
    if (!race_is_paused()) gfx_update_particles(D_800DAD94[D_800DA288]);
}

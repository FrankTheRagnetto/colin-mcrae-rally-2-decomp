/* race_update_countdown_state - Runs the five-second countdown before the start; at zero it releases the cars, starts recording the run and starts the ghost, the recorded rival and the music. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 id; u8 pad[7]; } Ent;
typedef struct { u8 n; Ent *e; } Menu;
typedef struct { u8 a, b; } Two;
typedef struct { u32 b0 : 12; u32 b12 : 4; u32 b16 : 16; } Opt;
extern u8 D_8005B050[];
extern s8 D_800D6BC6;
extern s32 D_800DA2A8;
extern u32 D_800DA2AC;
extern s32 D_800DA2B0;
extern u8 D_800DA2B4;
extern s32 D_800DA2D0;
extern s32 D_800DA2D4;
extern u8 D_800DA2D8[];
extern u8 D_800DA2E0[];
extern s32 D_800DA320[];
extern Two D_800E57D0;
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
s32 snd_get_music_volume(void);
u8 race_is_ghost_enabled(void);
s8 ai_get_computer_driver(u8);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
Opt *race_get_knockout_bracket(void);
u8 race_get_view_count(void);
u8 race_has_opponents_on_track(void);
u8 race_is_super_special_stage(void);
u8 race_has_rival_cars(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_time_trial(void);
void sys_request_state_change(Menu *, u8, u8, u32);
void snd_play_music(u8 *, s32, s32, s32, u8);
void race_run_tick(u8, s32);
void race_start_stopwatch(s32);
void race_update_stopwatch(s32);
void race_reset_stopwatch(s32);
s32 race_get_stopwatch(s32);
void race_reset_clock(void);
void ai_start_ghost(s16, s16);
void ai_stop_ghost(void);
void car_reset_for_new_run(u8, s32, s32);
s16 car_get_count(void);
s8 car_get_pad_port(s32);
void race_clear_unused_start_flag(void);
void replay_start_recording(s32, s32, u8);
void replay_start_playback(s32, s16, s16, u8);
void replay_stop_playback(s32);
void race_save_start_progress(void);
void ai_launch_rivals(s32);
void race_set_head_to_head_match(s32);

void race_update_countdown_state(Menu *arg0, u8 arg1) {
    s32 now, i;
    u8 go;

    D_800DA2D8[arg1] = 0;
    D_800DA2E0[arg1] = 0;
    D_800DA2D0 = 0;
    D_800DA2D4 = 0;
    D_800D6BC6 = -1;
    if (race_is_head_to_head_stage()) {
        D_800E57D0.a = 0;
        D_800E57D0.b = 0;
    }
    race_update_stopwatch(arg1);
    now = race_get_stopwatch(arg1);
    if (D_800DA2B4 != 0) {
        D_800DA2B0 = 0;
        race_start_stopwatch(arg1);
        race_reset_stopwatch(arg1);
        D_800DA2A8 = race_get_stopwatch(arg1);
        D_800DA2AC = 1;
        if (arg1 == arg0->n - 1) {
            D_800DA2B4 = 0;
        }
    } else if (arg1 == 0) {
        D_800DA2AC = now - D_800DA2A8;
        if (D_800DA2AC == 0) {
            D_800DA2AC = 1;
        }
    }
    if (arg1 == 0) {
        race_run_tick(arg0->e[0].id, 0);
    }
    race_clear_unused_start_flag();
    go = 0;
    if (race_get_game_mode() != 5 && race_get_game_mode() != 6 && race_get_game_mode() != 7) {
        race_get_game_mode();
    }
    if (D_800DA2AC >= 500) {
        go = 1;
    }
    if (go) {
        sys_request_state_change(arg0, arg1, 0, 2);
        race_reset_clock();
        if (race_has_opponents_on_track() && !race_is_super_special_stage()) {
            s32 n = race_get_view_count();
            s16 m = car_get_count();
            car_reset_for_new_run(n, m - race_get_view_count(), 0);
            if (race_has_rival_cars()) {
                ai_launch_rivals(0);
            }
        }
        if (race_has_rival_cars() || race_is_head_to_head_stage()) {
            race_save_start_progress();
            if (race_get_game_mode() == 4) {
                race_set_head_to_head_match(race_get_knockout_bracket()->b12);
            }
        }
        if (race_get_view_count() == 1 && race_is_super_special_stage()) {
            if (race_get_game_mode() == 4) {
                for (i = 0; i < 2; i++) {
                    if (car_get_pad_port(i) == -1) {
                        replay_stop_playback(D_800DA320[i]);
                        replay_start_playback(D_800DA320[i], 0, 0, i);
                    } else {
                        replay_start_recording(D_800DA320[i], 0, arg1);
                    }
                }
            } else if (race_is_super_special_stage()) {
                for (i = 0; race_is_time_trial() ? i < 1 : i < 2; i++) {
                    if (race_is_taking_turns()) {
                        if (i == 0) {
                            replay_start_recording(D_800DA320[0], 0, arg1);
                        } else {
                            replay_stop_playback(D_800DA320[1]);
                            replay_start_playback(D_800DA320[1], 0, 0, i);
                        }
                    } else {
                        if (ai_get_computer_driver(i) != -1) {
                            replay_stop_playback(D_800DA320[i]);
                            replay_start_playback(D_800DA320[i], 0, 0, i);
                        } else {
                            replay_start_recording(D_800DA320[i], 0, arg1);
                        }
                    }
                }
            }
        } else {
            replay_start_recording(D_800DA320[arg1], 0, arg1);
        }
        if (race_is_time_trial() && race_is_ghost_enabled()) {
            ai_stop_ghost();
            ai_start_ghost(0, 0);
        }
        race_start_stopwatch(arg1);
        if (race_has_rival_cars()) {
            s32 x = (snd_get_music_volume() << 16) / 100;
            snd_play_music(D_8005B050, x, 0x20, race_get_arcade_level() * 3 + race_get_arcade_race(), 1);
        }
    }
}

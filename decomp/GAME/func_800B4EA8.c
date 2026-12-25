/* hud_record_checkpoint_split - When a car passes a checkpoint, stores its split time, compares it with the time to beat, colours that piece of the progress bar, plays the faster or slower sound and shows the gap for 75 ticks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a, b, c, d, e, f; s32 g[12]; } R;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 p[0x60]; Col c[16]; } Row;
extern s32 D_800D71D8;
extern Col D_800D71E0;
extern Col D_800D71E4;
extern Col D_800D7224[];
extern s8 D_800E11FC;
extern R D_800E1200[];
extern s32 D_800E1290[];
extern Row D_800E1320[];
extern s32 D_800E1474;
extern u8 D_800E14A8[];
extern u8 D_800E14C4[];
u8 race_get_game_mode(void);
u8 sys_is_attract_demo(void);
u8 race_is_super_special_stage(void);
u8 replay_is_playing(u8);
u8 race_get_current_turn(void);
s32 snd_get_speech_volume(void);
s32 snd_get_car_sample_base(s32);
u8 race_is_checkpoint_passed_now(s32);
u8 race_is_start_line_crossed_now(s32);
u8 race_is_lap_completed_now(s32);
s32 race_get_last_checkpoint_lap(s32);
s32 race_get_last_checkpoint(s32);
s32 race_get_split_number(s32);
u8 race_has_rally_rival_times(void);
s32 race_get_player_position_at_split(s32, s32);
s32 race_get_lap_time(s32, s32);
void snd_play_effect(s32, s32);

void hud_record_checkpoint_split(s32 arg0) {
    s32 n, t;

    D_800E14C4[arg0] = 0;
    if (race_is_checkpoint_passed_now(arg0)) {
        if (race_is_super_special_stage()) {
            n = race_get_split_number(arg0);
        } else {
            n = race_get_last_checkpoint(arg0);
        }
        if (race_is_lap_completed_now(arg0)) {
            n = 1;
            D_800E1200[arg0].g[n] = race_get_lap_time(arg0, race_get_last_checkpoint_lap(arg0));
            D_800E1200[arg0].e = D_800E1474;
            D_800E1200[arg0].d = race_get_lap_time(arg0, race_get_last_checkpoint_lap(arg0));
            D_800E11FC = 0;
        } else if (n != 0) {
            D_800E1200[arg0].g[n] = D_800E1200[arg0].f;
            D_800E1200[arg0].e = D_800E1290[n];
            D_800E1200[arg0].d = D_800E1200[arg0].f;
        }
        if (race_is_start_line_crossed_now(arg0)) {
            D_800E11FC = 0;
        }
        if (D_800E1474 != D_800D71D8) {
            if (D_800E1200[arg0].g[n] - D_800E1200[arg0].g[n - 1] < D_800E1290[n] - D_800E1290[n - 1]) {
                D_800E1320[arg0].c[n - 1] = D_800D71E0;
            } else {
                D_800E1320[arg0].c[n - 1] = D_800D71E4;
            }
            if (n != 0) {
                if (D_800E1200[arg0].g[n] < D_800E1200[arg0].e) {
                    if (!sys_is_attract_demo() && !replay_is_playing(arg0)) {
                        t = snd_get_car_sample_base(arg0) + 13;
                        snd_play_effect(t, snd_get_speech_volume() * 3 / 4);
                    }
                } else {
                    if (!sys_is_attract_demo() && !replay_is_playing(arg0)) {
                        t = snd_get_car_sample_base(arg0) + 14;
                        snd_play_effect(t, snd_get_speech_volume());
                        t = snd_get_car_sample_base(arg0) + 14;
                        snd_play_effect(t, snd_get_speech_volume());
                    }
                }
            }
        }
        D_800E1200[arg0].c = n;
        if (race_get_game_mode() != 5 && race_get_game_mode() != 6 && n != 0) {
            D_800D7224[arg0].a = 0xFF;
            D_800E14A8[arg0] = 75;
        }
        if (race_get_game_mode() != 5 && race_get_game_mode() != 6 && race_get_game_mode() != 7 && race_get_game_mode() != 4) {
            if (race_has_rally_rival_times()) {
                D_800E1200[arg0].b = race_get_player_position_at_split(arg0 + race_get_current_turn(), D_800E1200[arg0].c);
            } else {
                D_800E1200[arg0].b = 15;
            }
        }
    }
}

/* hud_update_rival_gap - At each checkpoint of a race between cars, works out the time gap to the leader, or, for the leader, to the next car once it arrives, and plays the matching sound. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a, b, c, d, e, f; s32 g[12]; } R;
typedef struct { u8 r, g, b, a; } Col;
extern Col D_800D7224[];
extern R D_800E1200[];
extern u8 D_800E1460[];
extern s32 D_800E1464[];
extern u8 D_800E14A8[];
extern u8 D_800E14C4[];
extern u8 D_800E14C8[];
u8 sys_is_attract_demo(void);
u8 replay_is_playing(u8);
s32 race_get_clock(void);
s32 snd_get_speech_volume(void);
s32 snd_get_car_sample_base(s32);
u8 race_is_checkpoint_passed_now(s32);
s32 race_get_split_time_at(s32, s32);
s32 race_get_split_position(s32);
s32 race_get_split_follower(s32);
u8 race_has_follower_split(s32);
s32 race_get_leader_split_time(s32);
void snd_play_effect(s32, s32);

void hud_update_rival_gap(s32 arg0) {
    s32 t, u;

    if (race_is_checkpoint_passed_now(arg0)) {
        D_800E14C8[arg0] = 1;
        t = race_get_leader_split_time(arg0);
        D_800E1464[arg0] = race_get_clock() - t;
        if (race_get_split_position(arg0) > 0) {
            if (!sys_is_attract_demo() && !replay_is_playing(arg0)) {
                t = snd_get_car_sample_base(arg0) + 14;
                snd_play_effect(t, snd_get_speech_volume());
                t = snd_get_car_sample_base(arg0) + 14;
                snd_play_effect(t, snd_get_speech_volume());
            }
            D_800D7224[arg0].a = 0xFF;
            D_800E14A8[arg0] = 75;
            D_800E14C4[arg0] = 0;
            D_800E1460[arg0] = 0;
            D_800E1200[arg0].c = 1;
        } else {
            if (!sys_is_attract_demo() && !replay_is_playing(arg0)) {
                t = snd_get_car_sample_base(arg0) + 13;
                snd_play_effect(t, snd_get_speech_volume() * 3 / 4);
            }
            D_800E1460[arg0] = 1;
            D_800E14C4[arg0] = 1;
            D_800E1200[arg0].c = 1;
        }
    }
    if (race_has_follower_split(arg0) && D_800E1460[arg0]) {
        D_800E14C8[arg0] = 1;
        D_800E14C4[arg0] = 0;
        t = race_get_split_follower(arg0);
        u = race_get_clock();
        D_800E1464[arg0] = race_get_split_time_at(t, arg0) - u;
        D_800D7224[arg0].a = 0xFF;
        D_800E14A8[arg0] = 75;
        D_800E1200[arg0].c = 1;
        D_800E1460[arg0] = 0;
    }
    if (D_800E1460[arg0] && D_800E14C8[arg0]) {
        D_800D7224[arg0].a = 0xFF;
        D_800E14A8[arg0] = 75;
    }
}

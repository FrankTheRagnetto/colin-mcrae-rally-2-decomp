/* snd_update_speed_whine - Controls the engine sound layer that follows the car's speed instead of its revs, probably the gearbox whine: heard only on the throttle, it swells quickly and wavers after a change up in gears 1 to 3. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 f0, f4, f8, gear, load; u16 f14; } Info;
typedef struct { s32 f0, f4, max; } Tab;
extern Tab D_800D7724;
extern s32 D_800D772C;
extern s32 D_800D7998;
extern s32 D_800D79F4[];
extern s32 D_800E1C4C;
extern s32 D_800E1C74[];
extern s32 D_800E1C84[];
extern s32 D_800E1C8C[];
extern s32 D_800E1C94[];
extern s32 D_800E1CAC[];
extern s32 D_800E1CBC[];
extern s32 D_800E1CC4[];
u8 snd_is_playing(s32);
void snd_stop_effect(s32);
void snd_set_effect_volume(s32, s32);
void snd_set_effect_pitch(s32, s32);
s32 rand(void);
u8 replay_is_playing(u8);
u32 race_get_stopwatch(s32);
s32 snd_get_distance_volume(s32, s32);
u16 snd_apply_doppler(s32, s32, u16);
u8 snd_is_in_curve_range(s32, Tab *);
s32 snd_read_volume_curve(s32, Tab *);
s32 snd_read_pitch_curve(s32, Tab *);
u8 snd_is_simple_mix(void);

static inline u8 chk(s32 rev) {
    if (snd_is_simple_mix()) {
        return 0;
    }
    return snd_is_in_curve_range(rev, &D_800D7724);
}

void snd_update_speed_whine(s32 arg0, Info *arg1, s32 arg2) {
    s32 gear = arg1->gear;
    s32 rev = arg1->f8;
    u8 mute = arg1->f14 != 0;
    s32 sub, vol;
    u8 ok;

    if (D_800E1CAC[arg0] < gear) {
        if (snd_is_playing(D_800E1C8C[arg0])) {
            snd_stop_effect(D_800E1C8C[arg0]);
            D_800E1C8C[arg0] = -1;
        }
        if (snd_is_playing(D_800E1C84[arg0])) {
            snd_stop_effect(D_800E1C84[arg0]);
            D_800E1C84[arg0] = -1;
        }
        D_800E1CC4[arg0] = race_get_stopwatch(arg0);
    } else {
        race_get_stopwatch(arg0);
        D_800E1CC4[arg0] = -1;
    }
    if (D_800E1CAC[arg0] != gear && D_800E1CAC[arg0] < gear) {
        if ((rand() & 3) == 0) {
            D_800E1CBC[arg0] = race_get_stopwatch(arg0) + 100;
        } else {
            D_800E1CBC[arg0] = race_get_stopwatch(arg0);
        }
    }
    if ((u32)(gear - 1) < 3) {
        if (race_get_stopwatch(arg0) - D_800E1CBC[arg0] < 100) {
            sub = D_800D79F4[(race_get_stopwatch(arg0) - D_800E1CBC[arg0]) * 23 / 100];
        } else {
            sub = 0;
        }
    }
    if (rev < D_800D772C && gear != 0) {
        if (arg1->load == 100) {
            D_800E1C94[arg0] += 10;
            if (D_800E1C94[arg0] > 100) {
                D_800E1C94[arg0] = 100;
            }
        } else {
            D_800E1C94[arg0] = 0;
        }
        ok = chk(rev);
        if (!ok) {
            goto stop;
        }
        if (snd_is_playing(D_800E1C74[arg0])) {
            if (replay_is_playing(arg0)) {
                snd_set_effect_pitch(D_800E1C74[arg0], snd_apply_doppler(arg0, arg0, snd_read_pitch_curve(rev, &D_800D7724)));
            } else {
                snd_set_effect_pitch(D_800E1C74[arg0], snd_read_pitch_curve(rev, &D_800D7724));
            }
            vol = snd_read_volume_curve(rev, &D_800D7724);
            if (!mute) {
                if ((u32)(gear - 1) < 3) {
                    vol -= sub;
                }
                if (vol < 0) {
                    vol = 10;
                }
                vol = vol * D_800E1C94[arg0] / 100;
                if (D_800E1CC4[arg0] != -1) {
                    race_get_stopwatch(arg0);
                }
                if (vol < 0) {
                    vol = 0;
                }
                if (vol > 100) {
                    vol = 100;
                }
                snd_set_effect_volume(D_800E1C74[arg0], math_mul_fixed(snd_get_distance_volume(arg0, arg2), math_mul_fixed(D_800E1C4C, math_mul_fixed((vol << 16) / 100, D_800D7998))));
            }
        }
    } else {
stop:
        if (snd_is_playing(D_800E1C74[arg0])) {
            snd_set_effect_volume(D_800E1C74[arg0], 0);
            snd_set_effect_pitch(D_800E1C74[arg0], 0x3000);
        }
    }
}

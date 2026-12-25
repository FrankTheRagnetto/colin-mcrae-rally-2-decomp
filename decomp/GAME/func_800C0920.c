/* snd_mix_engine - Mixes a player's engine from several recordings: low revs, coasting, and pulling on the throttle, each with its own loudness and pitch curve. Adds the exhaust pops on gear changes and when lifting off at high revs. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 f0, f4, f8, gear, load; s8 f14, f15; } Info;
typedef struct { s32 f0, f4, max; } Tab;
typedef struct {
    u8 p0[0x1B2];
    u8 f1B2;
    u8 p1[0x589];
    s32 f73C;
    u8 p2[0x10];
    s32 f750;
    u8 p3[0x2D8];
    s32 fA2C;
} Car;
extern Tab D_800D73A8, D_800D73FC, D_800D7590;
extern s32 D_800D7980, D_800D7984, D_800D7988, D_800D798C, D_800D7990, D_800D7994, D_800D79A8, D_800D79AC;
extern u8 D_800D79B0[], D_800D79B4[], D_800D79B8[], D_800D79BC[];
extern s32 D_800D7A50[], D_800D7A58[];
extern Car *D_800DE5D0[];
extern s32 D_800E1C4C;
extern s32 D_800E1C54[], D_800E1C5C[], D_800E1C64[], D_800E1C6C[], D_800E1C7C[], D_800E1C84[], D_800E1C8C[], D_800E1C9C[], D_800E1CA4[], D_800E1CAC[], D_800E1CC4[], D_800E1CCC[];
extern u8 D_800E1CD4[], D_800E1CD6[];
extern u8 D_800E1CD8[];
extern u32 D_800E1CDC[], D_800E1CE4[];
extern s32 D_800E1CEC[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u8 race_is_cheat_on(s32);
void snd_set_effect_volume(s32, s32);
s32 snd_play_effect(s32, s32);
void snd_set_effect_pitch(s32, s32);
u8 snd_is_playing(s32);
void snd_stop_effect(s32);
s32 rand(void);
u32 sys_get_clock_hundredths(void);
u8 replay_is_playing(u8);
u32 race_get_stopwatch(s32);
void gfx_start_exhaust_flame(s32, s32);
void snd_update_speed_whine(s32, Info *, s32);
s32 snd_get_distance_volume(s32, s32);
u16 snd_apply_doppler(s32, s32, u16);
u8 snd_is_in_curve_range(s32, Tab *);
s32 snd_read_volume_curve(s32, Tab *);
s32 snd_read_pitch_curve(s32, Tab *);
u8 snd_is_simple_mix(void);
#define FADE(h) if (snd_is_playing(h[id])) { snd_set_effect_pitch(h[id], 0x3000); snd_set_effect_volume(h[id], 0); }
#define RSND w = rand(); D_800E1C7C[id] = snd_play_effect(D_800E1CEC[id] + 8 + w % 4, 0);
#define STOP(h) if (snd_is_playing(h[id])) { snd_stop_effect(h[id]); h[id] = -1; }
#define START(h, n) if (!snd_is_playing(h[id])) h[id] = snd_play_effect(D_800E1CEC[id] + n, 0);
#define VOL(v, m) math_mul_fixed(snd_get_distance_volume(id, ch), math_mul_fixed(D_800E1C4C, math_mul_fixed(v, m)))
#define PITCH(h, t) \
    if (replay_is_playing(id)) snd_set_effect_pitch(h[id], snd_apply_doppler(id, id, snd_read_pitch_curve(rev, &t))); \
    else snd_set_effect_pitch(h[id], snd_read_pitch_curve(rev, &t));
#define LOW(h, m) \
    if (snd_is_playing(h[id])) { \
        snd_set_effect_pitch(h[id], snd_read_pitch_curve(rev, &D_800D73A8)); \
        snd_set_effect_volume(h[id], VOL((snd_read_volume_curve(rev, &D_800D73A8) << 16) / 100, m)); \
    }
#define MID(h, m) \
    if (snd_is_playing(h[id])) { \
        v = VOL((snd_read_volume_curve(rev, &D_800D73FC) << 16) / 100, m); \
        v = math_mul_fixed(0x10000 - math_div_fixed(car->f750, car->f73C), v); \
        PITCH(h, D_800D73FC) \
        snd_set_effect_volume(h[id], v); \
    }

static inline s32 snd(s32 id, s32 n) { return D_800E1CEC[id] + n; }
static inline s32 play(s32 id, s32 n) { return snd_play_effect(D_800E1CEC[id] + n, 0); }
void snd_mix_engine(Info *s, s32 id, s32 ch) {
    u32 now;
    Car *car;
    s32 rev;
    s32 v, k, t, lo, hi, g, w, k2, k3;
#define K2 k
#define K3 k3


    u8 a, b, c, flag;

    now = sys_get_clock_hundredths();
    car = D_800DE5D0[id];
    rev = s->f0;
D_800D7A58[id] = s->gear;if (id) k = 5;if (s->gear >= 2) D_800D79B4[id] = 1;if (rev > 5000) D_800D79B8[id] = 1;
    a = snd_is_in_curve_range(rev, &D_800D73A8);
    b = snd_is_in_curve_range(rev, &D_800D73FC);
    c = snd_is_in_curve_range(rev, &D_800D7590);
    if (!a) {
        FADE(D_800E1C64)
        FADE(D_800E1C6C)
        STOP(D_800E1C64)
        STOP(D_800E1C6C)
    } else {
        START(D_800E1C64, 0)
        START(D_800E1C6C, 1)
        LOW(D_800E1C64, D_800D7980)
        LOW(D_800E1C6C, D_800D7984)
    }
    if (!b) {
        FADE(D_800E1C54)
        FADE(D_800E1C5C)
    } else {
        MID(D_800E1C54, D_800D7988)
        MID(D_800E1C5C, D_800D798C)
    }
    t = s->load;
    if (t - D_800E1CA4[id] > 20) {
        D_800E1CA4[id] += 20;
        t = D_800E1CA4[id];
    } else if (D_800E1CA4[id] - t > 10) {
        D_800E1CA4[id] -= 10;
        t = D_800E1CA4[id];
    }
    if (t < 0) t = 0;
    D_800E1CA4[id] = t;
    D_800E1C9C[id] = t;
    if (!snd_is_simple_mix()) {
        if (now - D_800E1CDC[id] > D_800E1CE4[id]) {
            if (D_800E1CD4[id]) {
                if ((D_800E1CD8 + 2)[id]) {
                    STOP(D_800E1C7C)
                    (D_800E1CD8 + 2)[id] = 0;
                }
                D_800E1CD4[id] = 0;
            }
            if (D_800E1CD6[id]) {
                D_800E1CD6[id] = 0;
                D_800E1CDC[id] = now;
                D_800E1CE4[id] = rand() % 10 + 5;
            } else if (s->f4 < 4000) {
                D_800E1CD6[id] = 1;
                D_800E1CDC[id] = now;
                g = 10;
                if (s->f4 > 3000) {
                    g = 0;
                    if (s->f4 < 5000) { g = s->f4 - 3000; g = 10 - g / 200; }
                }
                D_800E1CE4[id] = g;
            } else {
                D_800E1CDC[id] = now;
                D_800E1CE4[id] = rand() % 10 + 5;
            }
        }
        flag = 0;
        if (D_800D7A58[id] >= 2 && D_800D7A58[id] <= 6 && D_800E1CAC[id] != D_800D7A58[id] && D_800E1CAC[id] < D_800D7A58[id]) {
            switch (D_800D7A58[id]) {
            case 2:
                if (rand() % 100 >= 10) flag = 1;
                break;
            case 3:
                if (rand() % 100 >= 25) flag = 1;
                break;
            case 4:
                if (rand() % 100 >= 50) flag = 1;
                break;
            case 5:
                if (rand() % 100 >= 80) flag = 1;
            case 6:
                if (rand() % 100 >= 90) flag = 1;
                break;
            }
        }
        if (race_is_cheat_on(5) && car->fA2C > 0) flag = 1;
        if (s->gear == 0) {
            hi = 3000;
            lo = 2800;
        } else {
            hi = 5000;
            lo = 3000;
        }
        if (D_800D79BC[id]) {
            if (s->f4 < lo || s->load != 0) D_800D79BC[id] = 0;
        } else if (s->load == 0 && s->f4 > hi) {
            D_800D79BC[id] = 1;
            D_800E1CDC[id] = now;
            D_800E1CCC[id] = now;
            D_800E1CE4[id] = rand() % 10 + 10;
            D_800E1CD6[id] = 0;
        }
        if (D_800D79BC[id] || flag) {
            if (D_800E1CD8[id]) {
                STOP(D_800E1C7C)
                D_800E1CD8[id] = 0;
            }
            if (flag) {
                if (!snd_is_playing(D_800E1C7C[id])) {
                    RSND
                    (D_800E1CD8 + 2)[id] = 1;
                    D_800E1CDC[id] = now;
                    D_800E1CD4[id] = 1;
                    D_800E1CE4[id] = rand() % 10 + 5;
                    gfx_start_exhaust_flame(id, D_800E1CE4[id] / 4);
                }
                snd_set_effect_volume(D_800E1C7C[id], VOL(0x10000, D_800D79AC));
            } else if (D_800E1CD6[id]) {
                if (snd_is_playing(D_800E1C7C[id])) snd_set_effect_volume(D_800E1C7C[id], VOL(0, D_800D79AC));
                else D_800E1C7C[id] = -1;
            } else {
                if (!snd_is_playing(D_800E1C7C[id])) {
                    RSND
                    (D_800E1CD8 + 2)[id] = 1;
                }
                k = 100 - (now - D_800E1CDC[id]) * 100 / D_800E1CE4[id];
                snd_set_effect_volume(D_800E1C7C[id], VOL(0x10000, D_800D79AC));
                if (k == 100 && rand() % 100 < 75) gfx_start_exhaust_flame(id, rand() % 2 + 2);
            }
        } else if (s->load == 0) {
            if ((D_800E1CD8 + 2)[id]) {
                STOP(D_800E1C7C)
                (D_800E1CD8 + 2)[id] = 0;
            }
            if (s->f4 < lo) {
                if (!D_800E1CD8[id]) {
                    D_800E1C7C[id] = snd_play_effect(D_800E1CEC[id] + 12, 0);
                    D_800E1CD8[id] = 1;
                }
                K2 = (2800 - s->f4) / 56 + 50;
                snd_set_effect_volume(D_800E1C7C[id], VOL((K2 << 16) / 100, D_800D79AC));
            }
        } else {
            if (D_800E1CD8[id]) {
                STOP(D_800E1C7C)
                D_800E1CD8[id] = 0;
            }
        }
    }
    if (!c) {
        STOP(D_800E1C84)
        STOP(D_800E1C8C)
    } else if (D_800E1C9C[id] == 0) {
        STOP(D_800E1C84)
        STOP(D_800E1C8C)
        if (D_800D79B4[id] && D_800D79B8[id] && !D_800D79B0[id]) {
            snd_play_effect(D_800E1CEC[id] + 7, VOL(0x10000, D_800D79A8));
            D_800D79B0[id] = 1;
            D_800D79B4[id] = 0;
            D_800D79B8[id] = 0;
        }
    } else {
        K3 = D_800E1C9C[id] * snd_read_volume_curve(rev, &D_800D7590) / 100;
        if (D_800E1CC4[id] != -1) race_get_stopwatch(id);
        D_800D79B0[id] = 0;
        START(D_800E1C84, 5)
        PITCH(D_800E1C84, D_800D7590)
        snd_set_effect_volume(D_800E1C84[id], VOL((K3 << 16) / 100, D_800D7990));
        START(D_800E1C8C, 6)
        PITCH(D_800E1C8C, D_800D7590)
        snd_set_effect_volume(D_800E1C8C[id], VOL((K3 << 16) / 100, D_800D7994));
    }
    snd_update_speed_whine(id, s, ch);
    D_800D7A50[id] = car->f1B2;
    D_800E1CAC[id] = D_800D7A58[id];
}

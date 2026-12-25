/* snd_update_rain - Plays the noise of the rain, louder the harder it rains. In chase and cockpit views it rises in pitch and gets softer with speed; in other views it gets louder with speed. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 p[0x72C]; s32 speed; } Car;
typedef struct { u8 p[0x1C]; s32 h[10]; s32 v[28]; } Snd;
extern Car *D_800DE5D0[];
extern s32 D_800E1D88;
extern u8 D_800E1F98[];
extern s32 D_800E1FA0;
extern s32 D_800E1FA4;
extern Snd D_800E1FA8[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u8 snd_is_playing(s32);
void snd_set_effect_volume(s32, s32);
void snd_set_effect_pitch(s32, s32);
s32 snd_get_distance_volume(s32, s32);
void snd_start_tyre_sample(s32, s32, s32, s32, s32);
u8 gfx_get_falling_weather(s32);
s32 gfx_get_rain_amount(s32);
static inline void stop(s32 car, s32 k) {
    u32 base = (u32)D_800E1FA8;
    Snd *p = (Snd *)(car * 0xB4 + k * 4 + base);
    p->v[0] = -1;
    snd_stop_effect(p->h[0]);
    p->h[0] = -1;
}
void snd_update_rain(s32 arg0, s32 arg1) {
    Snd *s = &D_800E1FA8[arg0];
    s32 a, b, g, gain, vol, pitch;
    a = math_mul_fixed(D_800DE5D0[arg0]->speed, 0x431168) >> 16;
    if (a < 0) a = 0;
    if (a > 120) a = 120;
    vol = math_div_fixed(a << 16, 0x780000);
    b = math_mul_fixed(D_800DE5D0[arg0]->speed, 0x431168) >> 16;
    if (gfx_get_falling_weather(arg0) == 1) { gain = gfx_get_rain_amount(arg0); gain = math_mul_fixed(gain, 0x13333); }
    else gain = 0;
    if (D_800E1F98[arg0] == 0) {
        if (gain > 0x10000) gain = 0x10000;
        if (snd_is_playing(s->h[9])) stop(arg0, 9);
        if (b < 0) vol = 0;
        else if (b > 100) vol = 0x8000;
        else vol = 0x10000 - math_mul_fixed(0x8000, math_div_fixed(b << 16, 0x640000));
        gain = math_mul_fixed(gain, vol);
        if (b < 0) pitch = 0;
        else if (b > 100) pitch = 0x500;
        else pitch = b * 0x500 / 100;
        pitch += 0x3C00;
        if (!snd_is_playing(s->h[8])) snd_start_tyre_sample(arg0, D_800E1FA0, 8, math_mul_fixed(snd_get_distance_volume(arg0, arg1), math_mul_fixed(D_800E1D88, gain)), 0);
        snd_set_effect_volume(s->h[8], math_mul_fixed(snd_get_distance_volume(arg0, arg1), math_mul_fixed(D_800E1D88, gain)));
        snd_set_effect_pitch(s->h[8], pitch);
    } else {
        if (gain > 0x10000) gain = 0x10000;
        if (snd_is_playing(s->h[8])) stop(arg0, 8);
        if (!snd_is_playing(s->h[9])) snd_start_tyre_sample(arg0, D_800E1FA4, 9, math_mul_fixed(snd_get_distance_volume(arg0, arg1), math_mul_fixed(D_800E1D88, gain)), 0);
        gain = math_mul_fixed(gain, vol);
        snd_set_effect_volume(s->h[9], math_mul_fixed(snd_get_distance_volume(arg0, arg1), math_mul_fixed(D_800E1D88, gain)));
    }
}

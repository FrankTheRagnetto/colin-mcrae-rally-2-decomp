/* snd_play_crash_effect - Plays a knock or breakage sound for a car, quieter when far away; only four can sound at once and the oldest is cut off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_800E1D28;
extern s32 D_800E1D38[];
extern s32 D_800E1D48[];
extern s32 D_800E1D58[];
extern s32 D_800E1D68[];
extern s32 D_800E1D78[];
u8 snd_is_playing(s32);
void snd_stop_effect(s32);
s32 sys_get_clock_hundredths(void);
s32 snd_get_distance_volume(s32, s32);
s32 math_mul_fixed(s32, s32);
s32 snd_play_effect(s32, s32);

void snd_play_crash_effect(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 best = -1;
    u32 max = 0;
    s32 now = sys_get_clock_hundredths();
    s32 i, v;

    for (i = 0; i < 4; i++) {
        if (D_800E1D38[i] == -1) {
            best = i;
            break;
        }
    }
    if (best == -1) {
        best = 0;
        for (i = 0; i < 4; i++) {
            u32 d = now - D_800E1D48[i];
            if (d > max) {
                best = i;
                max = d;
            }
        }
    }
    if (D_800E1D38[best] != -1) {
        if (snd_is_playing(D_800E1D38[best])) {
            snd_stop_effect(D_800E1D38[best]);
        }
    }
    v = snd_get_distance_volume(arg0, arg3);
    D_800E1D38[best] = snd_play_effect(arg1, math_mul_fixed(v, math_mul_fixed(D_800E1D28, arg2)));
    D_800E1D48[best] = now;
    D_800E1D58[best] = arg2;
    D_800E1D68[best] = arg0;
    D_800E1D78[best] = arg3;
}

/* snd_mute_engines - Silences the engine sounds of the players' cars and stops those of the rivals, for example when the game is paused. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u32 a:3; u32 state:7; u32 b:22; } St;
extern St D_8004C660;
extern s32 D_800E1C44[];
extern s32 D_800E1C54[];
extern s32 D_800E1C5C[];
extern s32 D_800E1C64[];
extern s32 D_800E1C6C[];
extern s32 D_800E1C74[];
extern s32 D_800E1C7C[];
extern s32 D_800E1C84[];
extern s32 D_800E1C8C[];
u8 race_get_view_count(void);
u8 race_is_super_special_stage(void);
u8 snd_is_playing(s32);

void snd_mute_engines(void) {
    s32 i;
    s32 extra;

    if (race_get_view_count() == 1 && race_is_super_special_stage() && D_8004C660.state != 3) {
        extra = 1;
    } else {
        extra = 0;
    }
    for (i = 0; i < race_get_view_count() + extra; i++) {
        if (snd_is_playing(D_800E1C54[i])) {
            snd_set_effect_volume(D_800E1C54[i], 0);
        }
        if (snd_is_playing(D_800E1C5C[i])) {
            snd_set_effect_volume(D_800E1C5C[i], 0);
        }
        if (snd_is_playing(D_800E1C64[i])) {
            snd_set_effect_volume(D_800E1C64[i], 0);
        }
        if (snd_is_playing(D_800E1C6C[i])) {
            snd_set_effect_volume(D_800E1C6C[i], 0);
        }
        if (snd_is_playing(D_800E1C74[i])) {
            snd_set_effect_volume(D_800E1C74[i], 0);
        }
        if (snd_is_playing(D_800E1C7C[i])) {
            snd_set_effect_volume(D_800E1C7C[i], 0);
        }
        if (snd_is_playing(D_800E1C84[i])) {
            snd_set_effect_volume(D_800E1C84[i], 0);
        }
        if (snd_is_playing(D_800E1C8C[i])) {
            snd_set_effect_volume(D_800E1C8C[i], 0);
        }
    }
    for (i = 0; i < 2; i++) {
        if (D_800E1C44[i] != -1) {
            snd_stop_effect(D_800E1C44[i]);
        }
    }
}

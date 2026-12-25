/* snd_stop_effects - Stops the one-off sound effects that are still playing, for example when the game is paused. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E1D38[];
u8 race_get_view_count(void);
u8 snd_is_playing(s32);
void snd_stop_effect(s32);

void snd_stop_effects(void) {
    s32 i;

    for (i = 0; i < race_get_view_count(); i++) {
        if (snd_is_playing(D_800E1D38[i])) {
            snd_stop_effect(D_800E1D38[i]);
            D_800E1D38[i] = -1;
        }
    }
}

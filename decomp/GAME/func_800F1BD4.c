/* snd_set_firework_sound_base - Remembers the number of the first firework sound, so that whistles and bangs can be picked from the sounds loaded for the finale. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DB7CC;

void snd_set_firework_sound_base(s32 arg0) {
    D_800DB7CC = arg0;
}

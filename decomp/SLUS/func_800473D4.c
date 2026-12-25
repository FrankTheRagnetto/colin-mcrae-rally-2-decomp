/* menu_play_sound_id - Plays any given sound at the menu volume; used by the memory card messages. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8005AD64;

void menu_play_sound_id(s32 arg0) {
    if (arg0 >= 0) {
        snd_release_effect(snd_play_effect(arg0, D_8005AD64));
    }
}

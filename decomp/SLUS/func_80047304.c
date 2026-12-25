/* menu_play_sound - Plays one of the standard menu sounds on request: confirm, back, refused, change value or move. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8005AD64;
extern s32 D_8005AD68;
extern s32 D_8005AD6C;
extern s32 D_8005AD70;
extern s32 D_8005AD74;
extern s32 D_8005AD78;

void menu_play_sound(s32 arg0) {
    s32 var_a2;

    switch (arg0) {
    case 6:
        var_a2 = D_8005AD74;
        break;
    case 0:
        var_a2 = D_8005AD68;
        break;
    case 1:
        var_a2 = D_8005AD70;
        break;
    case 4:
        var_a2 = D_8005AD78;
        break;
    case 5:
        var_a2 = D_8005AD6C;
        break;
    }
    if (var_a2 >= 0) {
        snd_release_effect(snd_play_effect(var_a2, D_8005AD64));
    }
}

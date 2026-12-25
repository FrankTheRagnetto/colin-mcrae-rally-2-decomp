/* menu_close_main_sound_options - When the sound page of the options menu is left, keeps the new volumes and two-way sound switch, or puts back the old ones if the player cancelled. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 p0[3]; u8 val; u8 p4[0x10]; } E;
typedef struct { u8 p0[0x18]; E e[4]; } M;
extern s32 D_8009AF74;
extern s32 D_8009AF78;
extern s32 D_8009AF7C;
extern u8 D_8009AF80;
s32 snd_get_effects_volume(void);


void menu_close_main_sound_options(M *arg0, u8 arg1) {
    s32 v;
    if (arg1 != 0) {
        snd_set_music_volume(D_8009AF74);
        snd_set_effects_volume(D_8009AF78);
        snd_set_codriver_volume(D_8009AF7C);
        snd_set_stereo_option(D_8009AF80);
    } else {
        snd_set_music_volume(arg0->e[0].val * 10);
        snd_set_effects_volume(arg0->e[1].val * 10);
        snd_set_codriver_volume(arg0->e[2].val * 10);
        snd_set_stereo_option(arg0->e[3].val);
    }
    v = (snd_get_effects_volume() << 16) / 100;
    v /= 4;
    menu_set_sound_volume(v);
    snd_apply_menu_music_volume();
}


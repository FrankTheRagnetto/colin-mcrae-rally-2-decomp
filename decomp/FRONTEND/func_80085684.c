/* menu_open_main_sound_options - When the sound page of the options menu opens, shows the current music, effects and co-driver volumes and the two-way sound switch, and keeps a copy in case the player cancels. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AF74;
extern s32 D_8009AF78;
extern s32 D_8009AF7C;
extern s8 D_8009AF80;

void menu_open_main_sound_options(void *arg0) {
    D_8009AF74 = snd_get_music_volume();
    D_8009AF78 = snd_get_effects_volume();
    D_8009AF7C = snd_get_codriver_volume();
    D_8009AF80 = snd_get_stereo_option();
    M2C_FIELD(arg0, s8 *, 0x1B) = (s8) (snd_get_music_volume() / 10);
    M2C_FIELD(arg0, s8 *, 0x2F) = (s8) (snd_get_effects_volume() / 10);
    M2C_FIELD(arg0, s8 *, 0x43) = (s8) (snd_get_codriver_volume() / 10);
    M2C_FIELD(arg0, s8 *, 0x57) = snd_get_stereo_option();
}

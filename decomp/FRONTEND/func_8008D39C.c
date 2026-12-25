/* snd_start_menu_music - Starts the menu music from the disc at the volume chosen by the player. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8005B574;

void snd_start_menu_music(void) {
    snd_play_music(&D_8005B574, (snd_get_music_volume() << 0x10) / 100, 0x20, 8, 1);
}

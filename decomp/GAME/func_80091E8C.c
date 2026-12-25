/* snd_load_race_speech_safely - Frees the drawing memory, loads the race voices, then takes the drawing memory back. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void snd_load_race_speech_safely(void) {
    gfx_free_polygon_buffers();
    snd_load_race_speech();
    gfx_restore_polygon_buffers();
}

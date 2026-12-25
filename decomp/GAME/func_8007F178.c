/* car_unload_after_race - On leaving or changing a race, silences every sound and undoes everything set up since the cars began loading, which frees the cars. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DAEC8;

void car_unload_after_race(void) {
    snd_silence_all_voices();
    sys_run_cleanups(D_800DAEC8);
}

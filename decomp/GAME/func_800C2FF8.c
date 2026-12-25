/* snd_set_crash_volume - Sets the overall loudness of the knock, scrape and breakage sounds. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E1D28;

void snd_set_crash_volume(s32 arg0) {
    D_800E1D28 = arg0;
}

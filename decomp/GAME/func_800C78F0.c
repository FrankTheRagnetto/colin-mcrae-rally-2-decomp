/* snd_set_tyre_volume - Sets the general loudness of the tyre and rain sounds. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E1D88;

void snd_set_tyre_volume(s32 arg0) {
    D_800E1D88 = math_mul_fixed(arg0, 0x10000);
}

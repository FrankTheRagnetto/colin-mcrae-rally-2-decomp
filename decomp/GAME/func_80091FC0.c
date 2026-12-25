/* snd_get_speech_volume - Tells how loud the co-driver and other race voices are set. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DB220;

s32 snd_get_speech_volume(void) {
    return D_800DB220;
}

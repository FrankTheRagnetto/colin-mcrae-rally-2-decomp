/* snd_run_clean_up - Clean-up job that closes the sound system when the running part of the program ends. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80049A99;

s32 snd_run_clean_up(void) {
    snd_shut_down();
    D_80049A99 = 0;
    return 1;
}

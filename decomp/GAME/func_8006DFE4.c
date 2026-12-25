/* race_close_down - Closes the race before another part of the game takes over: silences all sounds and runs the waiting clean-up jobs, once only. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA2A0;
extern u8 D_800DA2A4;
extern s32 D_800DA2AC;

void race_close_down(void) {
    D_800DA2AC = 1;
    snd_silence_all_voices();
    if (D_800DA2A4 == 0) {
        sys_run_cleanups(D_800DA2A0);
        D_800DA2A4 = 1;
    }
}

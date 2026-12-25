/* snd_free_race_speech - Throws away the race voices from memory and forgets the pace notes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6EC8;
extern s32 D_800D6EDC;

s32 snd_free_race_speech(void) {
    if (D_800D6EC8 != 0) {
        sys_free_memory(D_800D6EC8);
        D_800D6EC8 = 0;
    }
    D_800D6EDC = 0;
    return 1;
}

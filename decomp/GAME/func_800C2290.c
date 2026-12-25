/* snd_free_engine_bank - Throws away the engine sounds loaded for the race and gives their memory back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E1CF4;

s32 snd_free_engine_bank(void) {
    snd_unload_last_bank();
    if (D_800E1CF4 != 0) {
        sys_free_memory(D_800E1CF4);
        D_800E1CF4 = 0;
    }
    return 1;
}

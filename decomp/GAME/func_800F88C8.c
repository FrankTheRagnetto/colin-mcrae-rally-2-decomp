/* replay_free_recordings - Frees the memory of all the recorded runs, up to ten in two groups of five, and sets both counts back to zero. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E14D4;
extern s32 D_800E14E4;
extern s32 D_800E14F8;
extern s32 D_800E1504;

s32 replay_free_recordings(void) {
    s32 *var_s0;
    s32 *var_s1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_s2;

    var_s2 = 0;
    var_s1 = &D_800E1504;
    var_s0 = &D_800E14E4;
    do {
        temp_a0 = *var_s0;
        if (temp_a0 != 0) {
            sys_free_memory(temp_a0);
            *var_s0 = 0;
        }
        temp_a0_2 = *var_s1;
        if (temp_a0_2 != 0) {
            sys_free_memory(temp_a0_2);
            *var_s1 = 0;
        }
        var_s1 += 1;
        var_s2 += 1;
        var_s0 += 1;
    } while (var_s2 < 5);
    D_800E14D4 = 0;
    D_800E14F8 = 0;
    return 1;
}

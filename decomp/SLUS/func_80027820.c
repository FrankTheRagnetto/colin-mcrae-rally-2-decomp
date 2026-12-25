/* snd_unload_last_bank - Removes the sound bank loaded last and gives back its sound memory. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049A94;
extern M2C_UNK D_80054D24;
extern M2C_UNK D_80054D34;

void snd_unload_last_bank(void) {
    s32 temp_a0;
    s32 temp_a0_2;

    if (D_80049A94 > 0) {
        temp_a0 = *((__typeof__(D_80054D24) *)((char *)&D_80054D24 + (D_80049A94 * 4)));
        if (temp_a0 != 0) {
            sys_free_memory(temp_a0);
            *((__typeof__(D_80054D24) *)((char *)&D_80054D24 + (D_80049A94 * 4))) = 0;
        }
        temp_a0_2 = *((__typeof__(D_80054D34) *)((char *)&D_80054D34 + (D_80049A94 * 4)));
        if (temp_a0_2 != 0) {
            SpuFree(temp_a0_2);
            *((__typeof__(D_80054D34) *)((char *)&D_80054D34 + (D_80049A94 * 4))) = 0;
        }
        D_80049A94 -= 1;
    }
}

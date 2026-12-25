/* gfx_free_sky - Gives back the memory used by the sky when the race is unloaded. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6A7C;
extern s8 D_800D6A80;
extern s32 D_800D6AE0;

void gfx_free_sky(void) {
    if (D_800D6A7C != 0) {
        sys_free_memory(D_800D6A7C);
        D_800D6A7C = 0;
    }
    D_800D6AE0 = 0;
    D_800D6A80 = 0;
}

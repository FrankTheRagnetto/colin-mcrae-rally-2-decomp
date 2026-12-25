/* gfx_free_weather - Gives back the memory used by the weather when the race closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D8D9C;
extern s32 D_800E3D30;
extern s32 D_800E4224;
extern s32 D_800E422C;

s32 gfx_free_weather(void) {
    if (D_800E422C != 0) {
        sys_free_memory(D_800E422C);
    }
    if (D_800E3D30 != 0) {
        sys_free_memory(D_800E3D30);
    }
    if (D_800E4224 != 0) {
        sys_free_memory(D_800E4224);
    }
    D_800D8D9C = 0;
    return 1;
}

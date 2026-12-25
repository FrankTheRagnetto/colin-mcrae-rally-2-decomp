/* trk_free_stage - Gives back the memory taken by the loaded stage when the race is closed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D8C98;
extern s8 D_800D8C9C;

s32 trk_free_stage(void) {
    if (D_800D8C98 != 0) {
        sys_free_memory(D_800D8C98);
        D_800D8C98 = 0;
    }
    D_800D8C9C = 0;
    return 1;
}

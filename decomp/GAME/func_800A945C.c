/* gfx_raise_particle - Lifts a puff by half its size, so that it sits on its starting point instead of being centred on it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void gfx_raise_particle(void *arg0) {
    u32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u32 *, 0x34);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + ((s32) (temp_v0 + (temp_v0 >> 0x1F)) >> 1));
}

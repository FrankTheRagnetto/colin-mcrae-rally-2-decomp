/* gfx_set_particle_limit - Sets how many particles may exist at once, without touching the memory reserved for them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B340;

void gfx_set_particle_limit(s32 arg0) {
    D_8004B340 = arg0;
}

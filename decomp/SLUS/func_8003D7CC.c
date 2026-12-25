/* gfx_set_particle_kinds - Tells the particle system which table of particle kinds to use and how many kinds it holds; with no table it forgets both. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B33C;
extern s32 D_8004B344;

void gfx_set_particle_kinds(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        D_8004B344 = arg1;
        D_8004B33C = arg0;
        return;
    }
    D_8004B344 = 0;
    D_8004B33C = 0;
}

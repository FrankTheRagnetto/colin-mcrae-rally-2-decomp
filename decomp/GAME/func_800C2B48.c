/* snd_is_simple_mix - Says whether this race uses the simpler sound mix with fewer sounds at once: no exhaust pops and one skid sound for the car instead of one for each wheel. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E1D24;

u8 snd_is_simple_mix(void) {
    return D_800E1D24;
}

/* race_reset_knockout_screen - Puts the knockout tournament screen back to its first step. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D725C;

void race_reset_knockout_screen(void) {
    D_800D725C = 0;
}

/* menu_get_effect_state - Tells whether one of the screen's opening effects has not started, is running or has finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007CD80;

s32 menu_get_effect_state(s32 arg0) {
    return ((union { u8 s[20]; struct { u8 p[12]; s32 f; } x; } *)&D_8007CD80)[arg0].x.f;
}

/* hud_allow_message - Allows one new message to be drawn, at the start of each view's race screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800DB3B8;

void hud_allow_message(void) {
    D_800DB3B8 = 0;
}

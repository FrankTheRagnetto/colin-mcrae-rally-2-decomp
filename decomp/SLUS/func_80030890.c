/* pad_set_button_repeat - Chooses which buttons repeat while held down, how long before the first repeat and how quickly they go on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049E18;
extern s32 D_80049E1C;
extern s32 D_80049E20;

void pad_set_button_repeat(s32 arg0, s32 arg1, s32 arg2) {
    D_80049E18 = arg0;
    D_80049E1C = (arg1 * 0x3C) / 100;
    D_80049E20 = (arg2 * 0x3C) / 100;
}

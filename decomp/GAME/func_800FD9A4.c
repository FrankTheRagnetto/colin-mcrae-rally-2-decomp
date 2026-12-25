/* race_set_head_to_head_match - Remembers which knockout match is about to be driven, so the rival's hold-back numbers of that match are used. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800FDA48;

void race_set_head_to_head_match(s32 arg0) {
    D_800FDA48 = arg0;
}

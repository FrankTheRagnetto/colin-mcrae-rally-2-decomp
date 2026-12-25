/* SetVideoMode - Sony library function (LIBETC). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B278;

s32 SetVideoMode(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_8004B278;
    D_8004B278 = arg0;
    return temp_v0;
}

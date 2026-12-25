/* func_80043124 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8005A910;

s32 func_80043124(s32 arg0) {
    volatile s32 *p = &D_8005A910;
    s32 temp_v0;

    temp_v0 = *p;
    *p = arg0;
    return temp_v0;
}

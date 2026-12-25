/* func_80038B28 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8005948C[];

u8 *func_80038B28(s32 arg0) {
    u8 *var_v0;

    var_v0 = D_8005948C;
    if (arg0 & 0xF0) {
        var_v0 = D_8005948C + 0xF0;
    }
    return var_v0;
}

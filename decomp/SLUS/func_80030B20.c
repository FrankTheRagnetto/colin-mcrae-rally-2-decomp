/* pad_get_type - Tells what kind of controller is plugged in at one place: normal, with sticks, twist type, or none. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80057EC4[];

s32 pad_get_type(s32 arg0) {
    u8 *p;

    if (arg0 >= 8) {
        return -1;
    }
    p = D_80057EC4;
    return *(s32 *)(arg0 * 0x6C + (u32)p);
}

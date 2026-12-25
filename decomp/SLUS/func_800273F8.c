/* sys_get_top_free_memory - Tells how much memory was left at the far end the last time a piece was asked for there. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049A8C;

s32 sys_get_top_free_memory(void) {
    return D_80049A8C - 0xC;
}

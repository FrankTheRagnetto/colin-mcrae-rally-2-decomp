/* sys_forget_all_memory - Marks all the working memory as free in one go, without cleaning it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049A84;
extern s32 D_80049A88;

void sys_forget_all_memory(void) {
    D_80049A84 = 0;
    D_80049A88 = 0;
}

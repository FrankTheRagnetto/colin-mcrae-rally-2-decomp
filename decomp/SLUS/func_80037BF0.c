/* _padSetRC2wait - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80059478;
extern s32 D_8005947C;

void _padSetRC2wait(s32 arg0) {
    D_8005947C = arg0;
    D_80059478 = *(volatile u16 *)0x1F801120;
}

/* _spu_FsetPCR - Sony library function (LIBSPU). */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 *volatile D_8004B740;

void _spu_FsetPCR(s32 arg0) {
    *D_8004B740 &= 0xFFF8FFFF;
    if (arg0 != 0) {
        *D_8004B740 |= 0x30000;
    } else {
        *D_8004B740 |= 0x50000;
    }
}

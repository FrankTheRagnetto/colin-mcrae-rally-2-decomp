/* DecDCTReset - Sony library function (LIBPRESS). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void DecDCTReset(s32 arg0) {
    if (arg0 == 0) {
        ResetCallback();
    }
    sony_mdec_reset_intro(arg0);
}

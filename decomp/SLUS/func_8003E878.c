/* PadSetAct - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern void *(*D_80049F28)(s32);

void PadSetAct(s32 arg0, s32 arg1, s8 arg2) {
    void *temp_v0;

    temp_v0 = D_80049F28(arg0);
    M2C_FIELD(temp_v0, s32 *, 0x28) = arg1;
    M2C_FIELD(temp_v0, s8 *, 0x34) = arg2;
}

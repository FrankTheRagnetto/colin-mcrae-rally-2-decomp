/* StartCARD - Sony library function (LIBCARD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK ChangeClearPAD(M2C_UNK);                    /* extern */
s32 EnterCriticalSection();                         /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */

s32 StartCARD(void) {
    s32 temp_s0;

    temp_s0 = EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    if (temp_s0 == 1) {
        ExitCriticalSection();
    }
    return 0;
}

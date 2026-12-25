/* SpuStart - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK EnableEvent(s32);                           /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
s32 OpenEvent(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
extern s32 D_8004A100;
extern s32 D_8004A168;
extern M2C_UNK _spu_FiDMA;

void SpuStart(void) {
    s32 temp_v0;

    if (D_8004A168 == 0) {
        D_8004A168 = 1;
        EnterCriticalSection();
        _SpuDataCallback(&_spu_FiDMA);
        temp_v0 = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        D_8004A100 = temp_v0;
        EnableEvent(temp_v0);
        ExitCriticalSection();
    }
}

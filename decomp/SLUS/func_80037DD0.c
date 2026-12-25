/* func_80037DD0 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK (*D_80049F2C)(s32);
extern s32 D_80049F60;
extern s32 D_80049F90;
extern s32 D_80049F94;

s32 func_80037DD0(void *arg0) {
    s32 var_a1;
    s32 var_v0;

    if (D_80049F94 != 0) {
        D_80049F2C(M2C_FIELD(arg0, s32 *, 0xC) + 0x1E0);
        D_80049F2C(M2C_FIELD(arg0, s32 *, 0xC) + 0x2D0);
    }
    var_a1 = 0;
    if (M2C_FIELD(arg0, u8 *, 0x37) == 0) {
        var_a1 = D_80049F60;
    }
    var_v0 = _padSioRW2(arg0, var_a1);
    if (var_v0 < 0) {
        return var_v0;
    }
    D_80049F90 = (var_v0 & 0xF) * 2;
    if (D_80049F90 == 0) {
        D_80049F90 = 0x20;
    }
    return 0;
}

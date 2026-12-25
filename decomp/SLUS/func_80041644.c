/* _spu_Fw - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u16 D_8004B748;
extern s32 D_8004B74C;
extern s32 D_8004B758;

s32 _spu_Fw(s32 arg0, s32 arg1) {
    if (D_8004B74C == 0) {
        _spu_t(2, D_8004B748 << D_8004B758);
        _spu_t(1);
        _spu_t(3, arg0, arg1);
    } else {
        func_80041148(arg0, arg1);
    }
    return arg1;
}

/* SpuWrite - Sony library function (LIBSPU): sends sound samples from memory to the sound chip. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B764;
extern s32 D_8004B768;

u32 SpuWrite(u8 *arg0, u32 arg1) {
    u32 var_s0;

    var_s0 = arg1;
    if (var_s0 > 0x7EFF0U) {
        var_s0 = 0x7EFF0;
    }
    _spu_Fw(arg0, var_s0);
    if (D_8004B768 == 0) {
        D_8004B764 = 0;
    }
    return var_s0;
}

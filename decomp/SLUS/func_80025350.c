/* gfx_enable_background_fill - Turns the automatic background fill on or off and hands back the previous setting so it can be restored. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern void *D_80049A00;

u8 gfx_enable_background_fill(u8 arg0) {
    u8 old;
    void *p = D_80049A00;

    old = M2C_FIELD(p, u8 *, 0x78);
    M2C_FIELD(p, u8 *, 0x78) = M2C_FIELD(p, u8 *, 0x20F4) = arg0 == 1;
    return old;
}

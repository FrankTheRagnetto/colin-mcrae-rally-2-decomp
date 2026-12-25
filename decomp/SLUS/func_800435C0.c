/* CD_getsector2 - Sony library function (LIBCD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern volatile u8 *D_8004BB60;
extern volatile u8 *D_8004BB64;
extern volatile s32 *D_8004BB68;
extern volatile s32 *D_8004BB6C;
extern volatile s32 *D_8004BB70;
extern volatile s32 *D_8004BB74;
extern volatile s32 *D_8004BB78;
extern volatile s32 *D_8004BB7C;

s32 CD_getsector2(s32 arg0, s32 arg1) {
    volatile s32 sp0;

    *D_8004BB60 = 0;
    *D_8004BB64 = 0x80;
    *D_8004BB6C = 0x21020843;
    *D_8004BB68 = 0x1325;
    *D_8004BB70 |= 0x8000;
    *D_8004BB78 = arg0;
    *D_8004BB7C = arg1 | 0x10000;
    while (!(*D_8004BB60 & 0x40)) {
    }
    *D_8004BB74 = 0x11400100;
    sp0 = *D_8004BB74;
    return 0;
}

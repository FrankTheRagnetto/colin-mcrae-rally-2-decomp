/* sys_get_cleanup_count - Tells how many clean-up jobs are waiting, so that a part of the game can later undo only what came after this moment. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049ECC;

s32 sys_get_cleanup_count(void) {
    return D_80049ECC;
}

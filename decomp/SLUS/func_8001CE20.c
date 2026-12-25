/* save_is_cheat_unlocked - Tells whether one of the eight bonus cheats has been won. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8004C66C;

s32 save_is_cheat_unlocked(s32 arg0) {
    s32 m = 1 << arg0;
    return D_8004C66C & m;
}

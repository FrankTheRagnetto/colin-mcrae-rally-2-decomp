/* save_set_cheat_unlocked - Opens or closes one of the eight bonus cheats in the saved settings; the game only uses it to open one after a won rally. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x20]; u8 f; } S;
extern S D_8004C64C;

void save_set_cheat_unlocked(s32 arg0, u8 arg1) {
    s32 m = 1 << arg0;

    if (arg1) {
        D_8004C64C.f |= m;
    } else {
        D_8004C64C.f &= ~m;
    }
}

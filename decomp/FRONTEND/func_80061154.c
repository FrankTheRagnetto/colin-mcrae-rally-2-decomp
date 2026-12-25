/* save_has_unlocks_changed - Tells whether something new was unlocked in the last race, so that the game offers to save it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8004925D;

u8 save_has_unlocks_changed(void) {
    return D_8004925D;
}

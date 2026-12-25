/* race_get_active_cheats - Gives all the bonus cheats working in this race at once; the game uses it to ask whether any is on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8004C66E;

u8 race_get_active_cheats(void) {
    return D_8004C66E;
}

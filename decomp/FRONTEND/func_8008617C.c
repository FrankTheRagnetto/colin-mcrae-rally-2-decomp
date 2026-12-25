/* menu_is_solo_challenge - Tells whether the challenge set-up page is for one player, who must face a computer opponent, so the line for no opponent is left out. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009AF60;

u8 menu_is_solo_challenge(void) {
    return D_8009AF60;
}

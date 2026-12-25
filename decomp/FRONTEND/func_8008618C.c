/* menu_get_challenge_min_offset - Gives the number to add to the second line of the challenge set-up page, because more players need a higher smallest value. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AF64;

s32 menu_get_challenge_min_offset(void) {
    return D_8009AF64;
}

/* race_clear_knockout_match_set_up - Clears the note saying that the next knock-out match has been set up, once the match screen has faded and the game moves on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6BF5;

void race_clear_knockout_match_set_up(void) {
    D_800D6BF5 = 0;
}

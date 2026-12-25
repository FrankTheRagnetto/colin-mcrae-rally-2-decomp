/* race_clear_unused_start_flag - Sets to zero a marker that nothing else in the race program looks at; it is called on every tick of the countdown and looks like a leftover. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800E119C;

void race_clear_unused_start_flag(void) {
    D_800E119C = 0;
}

/* race_continue_on_final_page_open - Starts the fade out and the move onwards as soon as the last page of the championship opens. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_continue_on_final_page_open(s32 arg0) {
    race_fade_and_continue(arg0, 0);
}

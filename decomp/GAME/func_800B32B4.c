/* race_continue_on_page_open - Moves the game on from the results as soon as a certain after-race page opens, with no fade and no question. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_continue_on_page_open(void) {
    race_leave_results_screen();
}

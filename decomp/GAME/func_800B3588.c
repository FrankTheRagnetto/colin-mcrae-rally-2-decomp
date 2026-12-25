/* race_leave_results - While the screen is black after the results, stops the replays, asks for the next step of the game and switches off the championship finale scene. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_leave_results(void) {
    race_leave_results_screen();
    race_rearm_finale_replay();
}

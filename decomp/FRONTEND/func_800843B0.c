/* menu_set_knockout_opponent_level - Runs when a line of the four-line computer opponent page is chosen: stores the line number as the level of the computer drivers in the knock-out challenge, where 0 means none. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_set_knockout_opponent_level(void *arg0) {
    race_set_challenge_cpu_level(M2C_FIELD(arg0, u8 *, 7));
}

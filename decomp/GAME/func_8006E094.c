/* race_request_exit - Marks that the race must be left for good, so the game goes back out instead of moving to the next go. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6BC1;

void race_request_exit(void) {
    D_800D6BC1 = 1;
}

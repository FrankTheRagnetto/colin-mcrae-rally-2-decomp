/* menu_leave_knockout - Runs when the player confirms leaving the knockout tournament: jumps to the closing step, which fades out and exits. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D725C;

void menu_leave_knockout(void) {
    D_800D725C = 7;
}

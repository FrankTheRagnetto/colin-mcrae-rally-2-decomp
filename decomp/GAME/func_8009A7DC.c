/* pad_enable_vibration - Allows controller vibration again, when a race is about to start and when one is being closed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6FE0;

void pad_enable_vibration(void) {
    D_800D6FE0 = 1;
}

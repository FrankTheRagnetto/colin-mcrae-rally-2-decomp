/* pad_disable_vibration - Forbids controller vibration; done when the results screen or the demo starts. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6FE0;

void pad_disable_vibration(void) {
    D_800D6FE0 = 0;
}

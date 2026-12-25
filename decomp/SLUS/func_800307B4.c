/* pad_can_vibrate - Tells whether a controller has the strong vibration motor ready. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 pad_can_vibrate(void) {
    return ((u32) M2C_FIELD(pad_get_state(), u32 *, 0x68) >> 0x1C) & 1;
}

/* pad_get_settings - Hands back the saved controller settings of one player: button layout, stick calibration and vibration. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8004C688;

void *pad_get_settings(s32 arg0) {
    return (__typeof__(D_8004C688) *)((char *)&D_8004C688 + (arg0 * 0x48));
}

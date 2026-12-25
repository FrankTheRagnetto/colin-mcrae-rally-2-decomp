/* race_get_knockout_rally - Tells in which rally the knockout tournament is driven. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u16 D_800504CE;

s32 race_get_knockout_rally(void) {
    return D_800504CE & 0xF;
}

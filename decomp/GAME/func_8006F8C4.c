/* race_get_clock - Tells the race time so far, in hundredths of a second. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA3DC;

s32 race_get_clock(void) {
    return D_800DA3DC;
}

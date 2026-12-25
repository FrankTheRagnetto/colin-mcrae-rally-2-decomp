/* race_has_rally_rival_times - Tells whether this stage has a loaded table of rival rally times, so the race screen knows if it can show real positions and times to beat. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E2B98;

u8 race_has_rally_rival_times(void) {
    return D_800E2B98;
}

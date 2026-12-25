/* cam_set_cockpit_file - Remembers where the interior of a player's car was loaded, so the inside view can be built from it later. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA984;

void cam_set_cockpit_file(s32 arg0, s32 arg1) {
    if (arg0 < 2) {
        *((__typeof__(D_800DA984) *)((char *)(__typeof__(D_800DA984) *)((char *)&D_800DA984 + (arg0 * 4)))) = arg1;
    }
}

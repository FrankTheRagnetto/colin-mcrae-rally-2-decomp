/* replay_is_playing - Tells whether a car is being driven by a recording rather than by a player. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 *D_800DA320[];

u8 replay_is_playing(u8 arg0) {
    u8 var_v0;
    u8 *temp_a0;

    temp_a0 = D_800DA320[arg0];
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, u8 *, 1);
    }
    return var_v0;
}

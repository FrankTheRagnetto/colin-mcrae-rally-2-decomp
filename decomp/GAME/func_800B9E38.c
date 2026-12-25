/* replay_get_stage_data_end - Gives the spot in memory just after the ready-made runs, where the next stage data can be put. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E1554;

s32 replay_get_stage_data_end(void) {
    return D_800E1554;
}

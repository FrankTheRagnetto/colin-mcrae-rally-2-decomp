/* save_copy_stage_time - Copies one stage time into a player's personal best. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void save_copy_stage_time(s32 *arg0, s32 *arg1) {
    *arg0 = *arg1;
}

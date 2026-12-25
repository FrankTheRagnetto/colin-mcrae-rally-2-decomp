/* race_add_result_to_arcade_standings - Adds this race's finishing order and times to the running standings of an arcade championship: points, wins and total time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA3E4;
extern M2C_UNK D_800E934A;

void race_add_result_to_arcade_standings(void) {
    race_add_arcade_result(&D_800E934A, &D_800DA3E4);
}

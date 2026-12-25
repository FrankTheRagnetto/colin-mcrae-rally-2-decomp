/* race_get_time_table_end - Gives the first free spot in memory after the rival time table, where the next stage data can be put. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E2B9C;

s32 race_get_time_table_end(void) {
    return D_800E2B9C;
}

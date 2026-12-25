/* race_get_state_table - Gives the list that says which phase each player is in (countdown, driving, finished, results). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA338;

M2C_UNK *race_get_state_table(void) {
    return &D_800DA338;
}

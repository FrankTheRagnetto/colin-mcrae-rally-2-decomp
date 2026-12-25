/* race_get_final_split_number - Hands back the number of the last timing point of the stage, the one that counts as the finish. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800E2574;

s8 race_get_final_split_number(void) {
    return D_800E2574;
}

/* race_get_knockout_bracket - Gives access to the knockout tournament board: which round it is, which match, and who meets whom. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800504CC;

M2C_UNK *race_get_knockout_bracket(void) {
    return &D_800504CC;
}

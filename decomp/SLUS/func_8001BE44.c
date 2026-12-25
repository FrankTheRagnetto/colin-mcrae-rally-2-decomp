/* loading_get_cars_folder - Gives the name of the disc folder that holds the cars. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800481D8;
extern M2C_UNK D_8004C604;

M2C_UNK *loading_get_cars_folder(void) {
    sprintf(&D_8004C604, &D_800481D8);
    return &D_8004C604;
}

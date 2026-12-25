/* trk_get_stage_path - Gives the disc name of the current stage's files, without the ending. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2CD0;

M2C_UNK *trk_get_stage_path(void) {
    return &D_800E2CD0;
}

/* track_get_stage - Tells which stage of the rally is being driven, counting from 0; number 10 is the special stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_800504C0;

s32 track_get_stage(void) {
    return ((u32) D_800504C0 >> 0x19) & 0x1F;
}

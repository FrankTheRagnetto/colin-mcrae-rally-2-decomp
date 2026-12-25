/* CdReadyCallback - Sony library function that chooses which routine is called each time the disc drive has a piece of data ready, and gives back the old one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B42C;

s32 CdReadyCallback(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_8004B42C;
    D_8004B42C = arg0;
    return temp_v0;
}

/* CdSyncCallback - Sony library function: sets which routine is called when the disc drive has carried out an order, and returns the previous one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B428;

s32 CdSyncCallback(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_8004B428;
    D_8004B428 = arg0;
    return temp_v0;
}

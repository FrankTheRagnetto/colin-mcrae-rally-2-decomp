/* race_get_lap_time - Gives the time a car took for a given lap. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x4C]; s32 t[15]; } T;
extern T D_800E9358[];

s32 race_get_lap_time(s32 arg0, s32 arg1) {
    return D_800E9358[arg0].t[arg1];
}

/* trk_get_stage_temperature - Finds the temperature of a stage, shown on the thermometer in the service area. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800504AD[];

void *trk_get_stage_temperature(s32 arg0) {
    return arg0 + D_800504AD;
}

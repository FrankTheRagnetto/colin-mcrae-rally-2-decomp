/* snd_get_car_sample_base - Tells the number of the first sample in a car's set of engine sounds; the split-time beeps are found counting on from it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E1CEC;

s32 snd_get_car_sample_base(s32 arg0) {
    return *((__typeof__(D_800E1CEC) *)((char *)(__typeof__(D_800E1CEC) *)((char *)&D_800E1CEC + (arg0 * 4))));
}

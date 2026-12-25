/* car_has_turbo - Tells whether a car model has one particular engine part that can wear out and be repaired, most likely the turbo. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80049230[];

u8 car_has_turbo(s32 arg0) {
    return *(arg0 + D_80049230);
}

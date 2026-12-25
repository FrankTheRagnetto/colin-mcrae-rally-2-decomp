/* car_get_slot_model - Tells which car model was loaded for a given place in the race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DB050;

s32 car_get_slot_model(s32 arg0) {
    return *((__typeof__(D_800DB050) *)((char *)(__typeof__(D_800DB050) *)((char *)&D_800DB050 + (arg0 * 4))));
}

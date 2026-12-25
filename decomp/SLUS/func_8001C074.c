/* car_get_base_model - Turns a car version into its base model, so the four Ford Focus versions count as the same car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80049160;

s32 car_get_base_model(s32 arg0) {
    return *((__typeof__(D_80049160) *)((char *)&D_80049160 + (arg0 * 4)));
}

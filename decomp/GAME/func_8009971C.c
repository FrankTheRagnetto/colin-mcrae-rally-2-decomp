/* car_get_damage_record - Hands back the damage record of a given car: how battered each part and wheel is. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DB634;

s32 car_get_damage_record(s32 arg0) {
    return *((__typeof__(D_800DB634) *)((char *)(__typeof__(D_800DB634) *)((char *)&D_800DB634 + (arg0 * 4))));
}

/* car_get_collision_box - Hands back the collision box of a given car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DB838;

void *car_get_collision_box(s32 arg0) {
    return (__typeof__(D_800DB838) *)((char *)(__typeof__(D_800DB838) *)((char *)&D_800DB838 + (arg0 * 0x94)));
}

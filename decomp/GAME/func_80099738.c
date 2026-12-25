/* car_lose_body_part - Marks one of the four loose body panels as fallen off for good, then updates the car's worn components. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6F60;

void car_lose_body_part(void *arg0, s32 arg1) {
    M2C_FIELD(((M2C_FIELD(arg0, s8 *, 0xABA) * 0x484) + D_800D6F60 + arg1), s8 *, 0x47B) = 1;
    car_apply_damage_to_parts(arg0);
}

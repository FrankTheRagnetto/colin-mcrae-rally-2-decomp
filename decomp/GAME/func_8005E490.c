/* gfx_aim_night_car_light - On night stages, turns a light so that it always lines up with the direction the car is pointing. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern void *D_800D6B18;
extern M2C_UNK D_800D8F44;

void gfx_aim_night_car_light(void) {
    void *temp_v0;

    temp_v0 = car_get();
    math_scale_vector(&D_800D8F44, temp_v0 + 0x31C, 0x170000);
    M2C_FIELD(&D_800D8F44, s32 *, 0) = (s32) (M2C_FIELD(&D_800D8F44, s32 *, 0) + M2C_FIELD(temp_v0, s32 *, 0x2A4));
    M2C_FIELD(&D_800D8F44, s32 *, 4) = (s32) (M2C_FIELD(&D_800D8F44, s32 *, 4) + M2C_FIELD(temp_v0, s32 *, 0x2A8));
    M2C_FIELD(&D_800D8F44, s32 *, 8) = (s32) (M2C_FIELD(&D_800D8F44, s32 *, 8) + M2C_FIELD(temp_v0, s32 *, 0x2AC));
    gfx_aim_light(M2C_FIELD(D_800D6B18, s32 *, 0x10), &D_800D8F44, temp_v0 + 0x2A4, 0);
}

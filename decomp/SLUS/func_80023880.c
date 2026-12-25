/* save_copy_arcade_result - Copies an arcade series result (place, points, time) into a player's personal best. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void save_copy_arcade_result(void *arg0, void *arg1) {
    s32 temp_v0;
    s32 temp_v0_2;

    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 4);
    temp_v0 = (M2C_FIELD(arg0, s32 *, 0) & ~7) | (M2C_FIELD(arg1, s32 *, 0) & 7);
    M2C_FIELD(arg0, s32 *, 0) = temp_v0;
    temp_v0_2 = (temp_v0 & ~0x18) | (M2C_FIELD(arg1, s32 *, 0) & 0x18);
    M2C_FIELD(arg0, s32 *, 0) = temp_v0_2;
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((temp_v0_2 & ~0x7E0) | (M2C_FIELD(arg1, s32 *, 0) & 0x7E0));
}

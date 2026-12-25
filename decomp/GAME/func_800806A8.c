/* car_set_detail_level - Switches one car between its detailed model (body and four wheels) and its simple stand-in, or hides both when the car is marked hidden. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void *car_get(s32);

void car_set_detail_level(s32 arg0, u8 arg1) {
    u8 var_a0;
    u8 var_a1;
    s32 flags;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    temp_v0 = car_get(arg0);
    var_a0 = 0;
    var_a1 = 0;
    flags = M2C_FIELD(temp_v0, s16 *, 0x91E);
    if (!(flags & 1)) {
        if (arg1) {
            var_a0 = 0xFF;
        } else {
            var_a1 = 0xFF;
        }
    }
    M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x6DC), s8 *, 0xB5) = var_a0;
    M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x6E0), s8 *, 0xB5) = var_a0;
    M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x6E4), s8 *, 0xB5) = var_a0;
    M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x6E8), s8 *, 0xB5) = var_a0;
    M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x6EC), s8 *, 0xB5) = var_a0;
    temp_v0_2 = M2C_FIELD(temp_v0, void **, 0x6F8);
    if (temp_v0_2 != NULL) {
        M2C_FIELD(temp_v0_2, s8 *, 0xB5) = var_a1;
    }
    temp_v0_3 = M2C_FIELD(temp_v0, void **, 0x6FC);
    if (temp_v0_3 != NULL) {
        M2C_FIELD(temp_v0_3, s8 *, 0xB5) = var_a1;
        M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x700), s8 *, 0xB5) = var_a1;
        M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x704), s8 *, 0xB5) = var_a1;
        M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x708), s8 *, 0xB5) = var_a1;
    }
}

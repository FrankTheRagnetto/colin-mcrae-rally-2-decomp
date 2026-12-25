/* car_upload_lamp_colors - Sends a car's freshly made lamp colours to video memory, so its lamps look lit or dark. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6B10;
extern M2C_UNK D_800D8F2C;

void car_upload_lamp_colors(s32 arg0) {
    s32 temp_s0;

    if (arg0 < D_800D6B10) {
        temp_s0 = *((__typeof__(D_800D8F2C) *)((char *)&D_800D8F2C + (arg0 * 4)));
        LoadImage(temp_s0, temp_s0 + 0x50);
        func_80028448(0);
        LoadImage(temp_s0 + 8, temp_s0 + 0x70);
        func_80028448(0);
    }
}

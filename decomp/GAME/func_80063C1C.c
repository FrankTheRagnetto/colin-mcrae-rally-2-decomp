/* menu_reset_custom_camera - The «default» line of the pause page for the adjustable chase camera: puts height, distance, follow delay and tilt back to the factory values and moves the four sliders to match. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V; extern V D_800DA25C;
extern s32 D_800DA268;
extern s16 D_800DA26C;

void menu_reset_custom_camera(void *arg0) {
    s32 a, b, c, d;

    D_800DA268 = 0xE0000;
    D_800DA26C = 0x2D;
    D_800DA25C.y = 0x18000;
    D_800DA25C.z = 0x68000;
    a = math_div_fixed((D_800DA268 - 0x80000) * (M2C_FIELD(arg0, u8 *, 0x42) - 1), 0x80000);
    b = math_div_fixed(D_800DA26C * (M2C_FIELD(arg0, u8 *, 0x56) - 1), 0x11C);
    c = math_div_fixed((D_800DA25C.y - 0x13333) * (M2C_FIELD(arg0, u8 *, 0x1A) - 1), 0xCCCD);
    d = math_div_fixed((D_800DA25C.z - 0x50000) * (M2C_FIELD(arg0, u8 *, 0x2E) - 1), 0x50000);
    M2C_FIELD(arg0, s8 *, 0x43) = (a + 0x8000) >> 0x10;
    M2C_FIELD(arg0, s8 *, 0x57) = (b + 0x8000) >> 0x10;
    M2C_FIELD(arg0, s8 *, 0x1B) = (c + 0x8000) >> 0x10;
    M2C_FIELD(arg0, s8 *, 0x2F) = (d + 0x8000) >> 0x10;
}

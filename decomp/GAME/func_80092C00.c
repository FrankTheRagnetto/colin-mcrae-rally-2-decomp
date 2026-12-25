/* gfx_init_paint_chip - Sets up a new chip flying off a car: remembers which car it came from, so it gets that car's colours, and picks one of ten random shapes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void gfx_init_paint_chip(void *arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg2, u8 *, 0xABA) << 8);
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) + (rand() % 10));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) M2C_FIELD(arg2, s32 *, 0xA18);
}

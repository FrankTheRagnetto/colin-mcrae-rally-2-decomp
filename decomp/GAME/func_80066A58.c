/* menu_apply_custom_camera - Turns the four slider positions of the adjustable camera page into real values: height 1.2 to 2.0, distance 5 to 10, follow delay 8 to 16, and tilt. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V; extern V D_800DA25C;
extern s32 D_800DA268;
extern s16 D_800DA26C;

void menu_apply_custom_camera(void *arg0) {
    D_800DA268 = ((s32) (M2C_FIELD(arg0, u8 *, 0x43) << 0x13) / (s32) (M2C_FIELD(arg0, u8 *, 0x42) - 1)) + 0x80000;
    D_800DA26C = (s16) ((s32) (M2C_FIELD(arg0, u8 *, 0x57) * 0x11C) / (s32) (M2C_FIELD(arg0, u8 *, 0x56) - 1));
    D_800DA25C.y = (s32) (((s32) (M2C_FIELD(arg0, u8 *, 0x1B) * 0xCCCD) / (s32) (M2C_FIELD(arg0, u8 *, 0x1A) - 1)) + 0x13333);
    D_800DA25C.z = (s32) (((s32) (M2C_FIELD(arg0, u8 *, 0x2F) * 0x50000) / (s32) (M2C_FIELD(arg0, u8 *, 0x2E) - 1)) + 0x50000);
}

/* gfx_alloc_car_shadows - Reserves and clears the memory for the shadows of all cars in the race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D729C;
extern s32 D_800D72A0;
extern M2C_UNK gfx_free_car_shadows;

void gfx_alloc_car_shadows(s32 arg0) {
    s32 temp_s0;
    s32 temp_v0;

    temp_s0 = arg0 * 0x108;
    temp_v0 = sys_alloc_memory(temp_s0);
    D_800D729C = temp_v0;
    sys_fill_memory(temp_v0, 0, temp_s0);
    D_800D72A0 = arg0;
    sys_register_cleanup(&gfx_free_car_shadows, 0);
}

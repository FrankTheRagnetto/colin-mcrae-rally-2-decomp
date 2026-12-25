/* car_alloc_model_parts - Sets aside memory, for each car, for its list of model pieces and its list of tyre and glass textures. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6B1C;
extern s32 D_800D8F50[];
extern s32 D_800D8F70[];
extern void car_free_model_parts();

void car_alloc_model_parts(s32 arg0) {
    s32 i;

    D_800D6B1C = arg0;
    sys_register_cleanup(car_free_model_parts, 0);
    for (i = 0; i < D_800D6B1C; i++) {
        D_800D8F50[i] = sys_alloc_memory(0xB4);
        D_800D8F70[i] = sys_alloc_memory(0x1C);
    }
}

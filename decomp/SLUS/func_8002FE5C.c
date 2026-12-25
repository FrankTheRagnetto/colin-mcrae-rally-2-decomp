/* gfx_free_glows - Gives back the memory of the glowing lamps when the race closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049DDC;
extern s32 D_80057E78;

s32 gfx_free_glows(void) {
    if (D_80057E78 != 0) {
        sys_free_memory(D_80057E78);
    }
    D_80049DDC = 0;
    return 1;
}

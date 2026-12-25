/* gfx_get_zoom - Says how strong the zoom of the 3D view is now. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049D54;

s32 gfx_get_zoom(void) {
    return D_80049D54;
}

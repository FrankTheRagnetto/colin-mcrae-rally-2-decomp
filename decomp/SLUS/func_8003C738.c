/* gfx_get_ambient_level - Tells how strong the general background light is set, so models being loaded leave room for it in their colours. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B324;

s32 gfx_get_ambient_level(void) {
    return D_8004B324;
}

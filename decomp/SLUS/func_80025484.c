/* gfx_clear_screen_textures - Empties the short list of textures that take their image from the picture itself and must be switched at every picture. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80049A5C;

void gfx_clear_screen_textures(void) {
    D_80049A5C = 0;
}

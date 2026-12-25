/* gfx_free_sprite_list - Gives back the memory of the list of flat pictures drawn in the 3D world. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80049C70;
extern s32 D_80049C74;
extern s32 D_80049C78;
extern s32 D_80049C7C;

void gfx_free_sprite_list(void) {
    if (D_80049C70 != 0) {
        if (D_80049C78 != 0) {
            sys_free_memory(D_80049C78);
        }
        D_80049C74 = 0;
        D_80049C7C = 0;
    }
    D_80049C70 = 0;
}

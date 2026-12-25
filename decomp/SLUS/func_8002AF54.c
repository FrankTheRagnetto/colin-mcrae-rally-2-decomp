/* gfx_create_sprite_list - Reserves room for the list of flat pictures to draw in the 3D world and empties it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80049C70;
extern s32 D_80049C74;
extern s32 D_80049C78;
extern s32 D_80049C7C;
extern M2C_UNK gfx_free_sprite_list;

void gfx_create_sprite_list(s32 arg0) {
    D_80049C74 = 0;
    if (D_80049C70 == 0) {
        D_80049C78 = sys_alloc_memory(arg0 * 0x24);
        D_80049C7C = arg0;
    }
    D_80049C70 = 1;
    sys_register_cleanup(&gfx_free_sprite_list, 0);
}

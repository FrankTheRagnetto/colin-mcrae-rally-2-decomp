/* trk_load_start_light_textures - Loads the two glow pictures used by the starting lights and sets them to be drawn as added light. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2670;

void trk_load_start_light_textures(void) {
    M2C_FIELD(&D_800E2670, s32 *, 0) = gfx_load_picture(cd_take_next_pack_item(), 0);
    M2C_FIELD(&D_800E2670, s32 *, 4) = gfx_load_picture(cd_take_next_pack_item(), 0);
    gfx_set_picture_blend(M2C_FIELD(&D_800E2670, s32 *, 0), 1);
    gfx_set_picture_blend(M2C_FIELD(&D_800E2670, s32 *, 4), 1);
    M2C_FIELD(&D_800E2670, s32 *, 8) = (s32) M2C_FIELD(&D_800E2670, s32 *, 0);
}

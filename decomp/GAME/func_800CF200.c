/* gfx_load_skid_textures - Loads the three pictures used for the marks that tyres leave on the ground and prepares the two triangles each piece of mark is drawn with. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x20]; u8 w, f21, h; } Tex;
typedef struct { Tex *tex; u8 r, g, b, a; s32 f8, fC; u8 uv[6]; } Mat;
extern Tex *D_800D8D5C;
extern Tex *D_800D8D60;
extern Tex *D_800D8D64;
extern Mat D_800E3A08;
extern Mat D_800E3A20;
extern Mat D_800E3A6C;
void gfx_set_picture_blend(Tex *, s32);
Tex *gfx_load_picture(s32 *, s32);
s32 *cd_take_next_pack_item(void);

void gfx_load_skid_textures(void) {
    D_800D8D5C = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800D8D60 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800D8D64 = gfx_load_picture(cd_take_next_pack_item(), 0);
    gfx_set_picture_blend(D_800D8D5C, 2);
    gfx_set_picture_blend(D_800D8D60, 1);
    gfx_set_picture_blend(D_800D8D64, 2);
    D_800E3A20.r = 0x12;
    D_800E3A20.g = 0x12;
    D_800E3A20.b = 0x12;
    D_800E3A20.a = 2;
    D_800E3A20.tex = D_800D8D5C;
    D_800E3A20.uv[0] = 0;
    D_800E3A20.uv[1] = 0;
    D_800E3A20.uv[2] = D_800D8D5C->w - 1;
    D_800E3A20.uv[3] = 0;
    D_800E3A20.uv[4] = 0;
    D_800E3A20.uv[5] = D_800D8D5C->h - 1;
    D_800E3A6C = D_800E3A20;
    D_800E3A6C.uv[0] = D_800D8D5C->w - 1;
    D_800E3A6C.uv[1] = 0;
    D_800E3A6C.uv[2] = 0;
    D_800E3A6C.uv[3] = D_800D8D5C->h - 1;
    D_800E3A6C.uv[4] = D_800D8D5C->w - 1;
    D_800E3A6C.uv[5] = D_800D8D5C->h - 1;
    D_800E3A08 = D_800E3A20;
}

/* hud_load_speedo_images - Gets the four pictures of the speedometer and rev counter ready and notes their sizes. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[0x20]; s16 w, h; } Img;
extern s32 D_800D7E40;
extern Img *D_800D7E44;
extern Img *D_800D7E48;
extern Img *D_800D7E4C;
extern Img *D_800D7E50;
extern Rect D_800D7E54;
extern Rect D_800D7E5C;
extern Rect D_800D7E64;
extern Rect D_800D7E6C;
Img *gfx_load_picture();

void hud_load_speedo_images(void) {
    D_800D7E40 = 0;
    D_800D7E44 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800D7E48 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800D7E4C = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800D7E50 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800D7E54.w = D_800D7E44->w;
    D_800D7E54.h = D_800D7E44->h;
    D_800D7E5C.w = D_800D7E4C->w;
    D_800D7E5C.h = D_800D7E4C->h;
    D_800D7E64.w = D_800D7E50->w;
    D_800D7E64.h = D_800D7E50->h;
    D_800D7E6C.w = D_800D7E48->w;
    D_800D7E6C.h = D_800D7E48->h;
}

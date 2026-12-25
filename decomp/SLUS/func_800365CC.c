/* gfx_draw_solid_picture - Draws a picture or a part of it at its own size, tinted with a colour and never see-through; used for the waving flag, the player figures and the stage map. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b; } Color;
typedef struct { u16 x, y, w, h; } Rect;
typedef struct { u16 x, y; } Pos;
typedef struct { u16 unk0; u16 clut; u16 unk4; u16 tpage; u16 unk8[2]; u16 px; u16 py; u16 unk10[6]; Rect rect; u16 mode; } Img;
typedef struct { u8 addr[3]; u8 len; u32 code0; u32 code1; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } TSprt;
TSprt *gfx_alloc_packet(s32);

s32 gfx_draw_solid_picture(Img *img, Rect *r, Pos *pos, Color *c) {
    TSprt *p;
    u16 x, y, u, v; s32 t, w; u16 m;

    if (r == 0) {
        r = &img->rect;
    }
    p = gfx_alloc_packet(0x1C);
    p->len = 6;
    p->code0 = 0xE1000200;
    p->code = 0x64;
    p->code1 = 0;
    p->r0 = c->r >> 1;
    p->g0 = c->g >> 1;
    p->b0 = c->b >> 1;
    ((u8 *)p)[7] &= ~2;
    t = 2 - img->mode;
    w = img->px & 0x3F;
    u = r->x + (w << t);
    u &= 0xFF >> img->mode;
    x = pos->x;
    y = pos->y;
    v = r->y + (img->py & 0xFF);
    p->x0 = x;
    p->y0 = y;
    p->u0 = u;
    p->v0 = v;
    p->w = r->w;
    p->h = r->h;
    p->clut = img->clut;
    p->code0 = (img->tpage & 0x9FF) | 0xE1000200;
    gfx_queue_in_layer(0, p);
    return 1;
}

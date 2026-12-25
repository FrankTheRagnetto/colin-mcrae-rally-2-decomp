/* gfx_draw_screen_triangle - Draws one plain coloured triangle straight on the screen; the needle of the rev counter is made of these. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[3]; u8 len; u8 r, g, b, code; s16 xy[6]; } P;
P *gfx_alloc_packet(s32);
void gfx_draw_screen_triangle(s32 *arg0, s32 *arg1, s32 *arg2, u8 *arg3) {
    P *p;

    p = gfx_alloc_packet(0x14);
    p->len = 4;
    p->code = 0x20;
    p->r = arg3[0];
    p->g = arg3[1];
    p->b = arg3[2];
    p->xy[0] = arg0[0] >> 16;
    p->xy[1] = arg0[1] >> 16;
    p->xy[2] = arg1[0] >> 16;
    p->xy[3] = arg1[1] >> 16;
    p->xy[4] = arg2[0] >> 16;
    p->xy[5] = arg2[1] >> 16;
    gfx_queue_in_layer(0, p);
}

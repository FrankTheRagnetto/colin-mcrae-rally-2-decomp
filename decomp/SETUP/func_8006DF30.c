/* gfx_draw_box_outline - Draws the empty outline of a rectangle with lines two dots thick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct { u8 p[0x38]; s32 f38; } G;
extern G *D_80049A00;
void gfx_draw_color_box(s32 *, RC *, s32, s32);

void gfx_draw_box_outline(RC *arg0, s32 arg1) {
    RC r;

    r.x = arg0->x;
    r.w = arg0->w;
    r.h = 2;
    r.y = arg0->y;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 1);
    r.y = arg0->y + arg0->h - 2;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 1);
    r.y = arg0->y;
    r.h = arg0->h;
    r.w = 2;
    r.x = arg0->x;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 1);
    r.x = arg0->x + arg0->w - 2;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 1);
}

/* gfx_draw_frame - Draws the thin outline of a rectangle in one colour, one dot thick; the camera page uses it as the body of its sliders. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 p[0x38]; s32 f38; } G;
extern G *D_80049A00;
u8 gfx_draw_color_box(s32 *, R *, s32, s32);
void gfx_draw_frame(R *arg0, s32 arg1) {
    R r;
    r.x = arg0->x; r.y = arg0->y; r.w = arg0->w; r.h = 1;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 0);
    r.x = arg0->x + arg0->w; r.y = arg0->y; r.w = 1; r.h = arg0->h + 1;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 0);
    r.x = arg0->x; r.y = arg0->y + arg0->h; r.w = arg0->w; r.h = 1;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 0);
    r.x = arg0->x; r.y = arg0->y; r.w = 1; r.h = arg0->h;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 0);
}

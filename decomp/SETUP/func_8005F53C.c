/* menu_draw_box_border - Draws the thin border around the memory card window, with the top and bottom lines a little darker than the sides. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 r, g, b, cd; } C;
typedef struct { u8 p[0x38]; s32 f38; } G;
extern G *D_80049A00;
u8 gfx_draw_color_box(s32 *, R *, C *, s32);
void menu_draw_box_border(R *arg0, C *arg1) {
    R r;
    C c;
    r.x = arg0->x; r.y = arg0->y + 1; r.w = 1; r.h = arg0->h - 2;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 1);
    r.x = arg0->x + arg0->w - 1;
    gfx_draw_color_box(&D_80049A00->f38, &r, arg1, 1);
    c.r = arg1->r * 3 / 4;
    c.g = arg1->g * 3 / 4;
    c.b = arg1->b * 3 / 4;
    c.cd = arg1->cd;
    r.x = arg0->x; r.w = arg0->w; r.y = arg0->y - 1; r.h = 2;
    gfx_draw_color_box(&D_80049A00->f38, &r, &c, 1);
    r.y = arg0->y + arg0->h - 1;
    gfx_draw_color_box(&D_80049A00->f38, &r, &c, 1);
}

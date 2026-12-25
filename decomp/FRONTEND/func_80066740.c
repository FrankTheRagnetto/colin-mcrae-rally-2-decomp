/* menu_draw_box_outline - Draws a thin outline around a box: the sides in the given colour, the top and bottom two dots thick and a quarter darker. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, cd; } Col;
typedef struct { u8 pad0[0x38]; u8 unk38[1]; } Scr;
extern Scr *D_80049A00;
void gfx_draw_color_box(void *, Rect *, Col *, s32);

void menu_draw_box_outline(Rect *arg0, Col *arg1) {
    Rect r;
    Col c;

    r.x = arg0->x;
    r.y = arg0->y + 1;
    r.w = 1;
    r.h = arg0->h - 2;
    gfx_draw_color_box(D_80049A00->unk38, &r, arg1, 1);
    r.x = arg0->x + arg0->w - 1;
    gfx_draw_color_box(D_80049A00->unk38, &r, arg1, 1);
    c.r = arg1->r * 3 / 4;
    c.g = arg1->g * 3 / 4;
    c.b = arg1->b * 3 / 4;
    c.cd = arg1->cd;
    r.x = arg0->x;
    r.w = arg0->w;
    r.y = arg0->y - 1;
    r.h = 2;
    gfx_draw_color_box(D_80049A00->unk38, &r, &c, 1);
    r.y = arg0->y + arg0->h - 1;
    gfx_draw_color_box(D_80049A00->unk38, &r, &c, 1);
}

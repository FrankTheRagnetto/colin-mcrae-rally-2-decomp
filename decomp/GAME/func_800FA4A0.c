/* menu_draw_knockout_box - Draws one driver's box on the knockout board: optional filled background, optional thin border, and optional picture laid over it to mark the loser. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[0x38]; u8 unk38[1]; } Scr;
typedef struct { u8 pad0[0x1C]; u8 unk1C[4]; u16 w, h; } Tex;
extern Scr *D_80049A00;
void gfx_draw_color_box(void *, Rect *, void *, s32);
void gfx_draw_picture_part(Tex *, void *, Rect *, void *, s32, s32);
Tex *menu_get_box_mark_picture(void);

void menu_draw_knockout_box(Rect *arg0, void *arg1, void *arg2, u8 arg3) {
    Rect r, t;

    if (arg1 != 0) {
        gfx_draw_color_box(D_80049A00->unk38, arg0, arg1, 0);
    }
    if (arg2 != 0) {
        r.x = arg0->x;
        r.y = arg0->y;
        r.w = arg0->w;
        r.h = 1;
        gfx_draw_color_box(D_80049A00->unk38, &r, arg2, 0);
        r.x = arg0->x + arg0->w;
        r.y = arg0->y;
        r.w = 1;
        r.h = arg0->h + 1;
        gfx_draw_color_box(D_80049A00->unk38, &r, arg2, 0);
        r.x = arg0->x;
        r.y = arg0->y + arg0->h;
        r.w = arg0->w;
        r.h = 1;
        gfx_draw_color_box(D_80049A00->unk38, &r, arg2, 0);
        r.x = arg0->x;
        r.y = arg0->y;
        r.w = 1;
        r.h = arg0->h;
        gfx_draw_color_box(D_80049A00->unk38, &r, arg2, 0);
    }
    if (arg3) {
        Tex *a;

        t.x = arg0->x - 1;
        t.y = arg0->y - 2;
        t.w = menu_get_box_mark_picture()->w;
        t.h = menu_get_box_mark_picture()->h;
        a = menu_get_box_mark_picture();
        gfx_draw_picture_part(a, menu_get_box_mark_picture()->unk1C, &t, arg2, 0, 0);
    }
}

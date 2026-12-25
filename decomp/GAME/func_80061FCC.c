/* menu_draw_pause_confirm - Draws the pause pages that ask for confirmation before restarting or quitting, with the chosen row highlighted. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { s32 p0; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
typedef struct { s32 p0, p4; u8 *text; s16 id; s16 pE; s32 p10; } Item;
typedef struct { s32 p0; s16 p4; s8 n, sel;  Item it[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_800D6B5C[];
extern u8 D_800D6B60[];
extern u8 D_800D6B74[];
extern Spr *D_800DA1F4;
extern Spr *D_800DA1F8;
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void text_set_unused_value(s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);
void menu_draw_pause_title(void);

void menu_draw_pause_confirm(Menu *arg0) {
    Rect r;
    s32 i;
    s32 y;
    u8 *a, *b;

    r.x = 0;
    r.y = 0;
    r.w = D_80049A00->w;
    r.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->env, &r, D_800D6B74, 0);
    gfx_draw_color_box(D_80049A00->env, &r, D_800D6B74, 0);
    menu_draw_pause_title();
    r.x = D_80049A00->w * 109 / 640;
    r.w = D_800DA1F4->r.w;
    r.h = D_800DA1F4->r.h;
    y = D_80049A00->h * 170 / 480;
    for (i = 0; i < arg0->n; i++) {
        r.y = y - 8; if (arg0->it[i].text != 0) { b = arg0->it[i].text; a = b; } else {
            a = text_get_string(arg0->it[i].id);
            b = text_get_string(arg0->it[i].id + 1);
        }
        if (arg0->sel == i) {
            text_draw_string(1, a, D_80049A00->w * 134 / 640, y, D_800D6B5C, 0x11);
            text_draw_string(0, b, D_80049A00->w * 134 / 640, D_80049A00->h * 17 / 480 + y, D_800D6B5C, 0x11);
            gfx_draw_picture_part(D_800DA1F4, &D_800DA1F4->r, &r, D_800D6B5C, 0, 0);
        } else {
            text_draw_string(1, a, D_80049A00->w * 134 / 640, y, D_800D6B60, 0x11);
            text_draw_string(0, b, D_80049A00->w * 134 / 640, D_80049A00->h * 17 / 480 + y, D_800D6B60, 0x11);
            gfx_draw_picture_part(D_800DA1F8, &D_800DA1F8->r, &r, D_800D6B60, 0, 0);
        }
        y += D_80049A00->h * 54 / 480;
    }
    text_set_unused_value(0);
}

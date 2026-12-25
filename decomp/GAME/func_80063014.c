/* menu_draw_pause_sound - Draws the sound page of the pause menu: the volumes as numbers from 0 to 100, the two sound modes side by side, and the way back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
typedef struct { s16 id; s16 x2; s16 type; u8 x6; u8 val; u8 pad8[12]; } Item;
typedef struct { u8 pad0[6]; s8 n; s8 cur; u8 pad8[12]; Item item[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005AEF4[];
extern u8 D_800D6B5C[];
extern u8 D_800D6B60[];
extern u8 D_800D6B64[];
extern u8 D_800D6B74[];
extern Spr *D_800DA1F4;
extern Spr *D_800DA1F8;
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void text_set_unused_value(s32);
void sprintf(u8 *, u8 *, u8 *, s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);
void menu_draw_pause_title(void);

#define X (D_80049A00->w * 134 / 640)
#define Y (D_80049A00->h * 170 / 480 + i * (D_80049A00->h * 54 / 480))

static inline void pair(u8 font, s32 i, u8 *c1, u8 *c2) {
    text_draw_string(font, text_get_string(0x1E), X, Y, c1, 0x11);
    text_draw_string(font, text_get_string(0x1D), X + D_80049A00->w / 64 + text_measure_width(1, text_get_string(0x1E)), Y, c2, 0x11);
}

void menu_draw_pause_sound(Menu *arg0) {
    Rect r;
    s32 i;
    u8 font;
    u8 *c1, *c2;

    r.x = 0;
    r.y = 0;
    r.w = D_80049A00->w;
    r.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->x38, &r, D_800D6B74, 0);
    gfx_draw_color_box(D_80049A00->x38, &r, D_800D6B74, 0);
    menu_draw_pause_title();
    r.x = D_80049A00->w * 109 / 640;
    r.w = D_800DA1F4->r.w;
    r.h = D_800DA1F4->r.h;
    for (i = 0; i < arg0->n; i++) {
        if (arg0->cur == i) {
            c1 = D_800D6B5C;
            c2 = D_800D6B60;
            font = 1;
        } else {
            c1 = D_800D6B60;
            c2 = D_800D6B64;
            font = 1;
        }
        switch (arg0->item[i].type) {
        case 0:
        case 1:
        case 2:
            sprintf(D_80054B6C, D_8005AEF4, text_get_string(arg0->item[i].id), arg0->item[i].val * 10);
            text_draw_string(font, D_80054B6C, X, Y, c1, 0x11);
            break;
        case 3:
            if (arg0->item[i].val == 0) {
                pair(font, i, c1, c2);
            } else {
                pair(font, i, c2, c1);
            }
            break;
        case 4:
            text_draw_string(font, text_get_string(arg0->item[i].id), X, Y, c1, 0x11);
            break;
        }
        r.y = Y - 8;
        if (arg0->cur == i) {
            gfx_draw_picture_part(D_800DA1F4, &D_800DA1F4->r, &r, D_800D6B5C, 0, 0);
        } else {
            gfx_draw_picture_part(D_800DA1F8, &D_800DA1F8->r, &r, D_800D6B60, 0, 0);
        }
    }
    text_set_unused_value(0);
}

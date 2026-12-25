/* menu_draw_race_display - Draws the pause page for the race screen: each on-screen item with its possible settings written side by side, the current one highlighted, plus the default and back lines. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
typedef struct { s16 id; s16 x2; s16 type; u8 cnt; u8 val; u8 pad8[12]; } Item;
typedef struct { u8 pad0[6]; s8 n; s8 cur; u8 pad8[12]; Item item[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_800D6B5C[];
extern u8 D_800D6B60[];
extern u8 D_800D6B64[];
extern u8 D_800D6B74[];
extern Spr *D_800DA1F4;
extern Spr *D_800DA1F8;
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 text_measure_width(s32, u8 *);
void text_set_unused_value(s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);
u8 *strcpy(u8 *, u8 *);
u8 gfx_is_split_screen(void);

#define X (D_80049A00->w * 134 / 640)
#define Y (D_80049A00->h * 170 / 480 + i * (D_80049A00->h * 42 / 480))

void menu_draw_race_display(Menu *arg0) {
    Rect r;
    s32 i, j, x;
    u8 font;
    u8 *col;

    r.x = 0;
    r.y = 0;
    r.w = D_80049A00->w;
    r.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->x38, &r, D_800D6B74, 1);
    r.x = D_80049A00->w * 109 / 640;
    r.w = D_800DA1F4->r.w;
    r.h = D_800DA1F4->r.h;
    for (i = 0; i < arg0->n; i++) {
        if (arg0->cur == i) {
            col = D_800D6B5C;
            font = 1;
        } else {
            col = D_800D6B60;
            font = 1;
        }
        switch (arg0->item[i].type) {
        case 0:
        case 1:
        case 3:
            strcpy(D_80054B6C, text_get_string(arg0->item[i].id));
            x = X;
            text_draw_string(font, D_80054B6C, x, Y, col, 0x11);
            for (j = 0; j < arg0->item[i].cnt; j++) {
                s32 id;

                x += D_80049A00->w * 10 / 640 + text_measure_width(font, D_80054B6C);
                if (arg0->item[i].val == j) {
                    col = D_800D6B5C;
                    font = 1;
                } else {
                    col = D_800D6B60;
                    font = 1;
                }
                id = j + 0x9C;
                text_draw_string(font, text_get_string(id), x, Y, col, 0x11);
                strcpy(D_80054B6C, text_get_string(id));
            }
            break;
        case 2:
            strcpy(D_80054B6C, text_get_string(arg0->item[i].id));
            x = X;
            text_draw_string(font, D_80054B6C, x, Y, col, 0x11);
            if (arg0->item[i].cnt == 2) {
                for (j = 0; j < arg0->item[i].cnt; j++) {
                    s32 id;

                    x += D_80049A00->w * 10 / 640 + text_measure_width(font, D_80054B6C);
                    if (arg0->item[i].val == j) {
                        col = D_800D6B5C;
                        font = 1;
                    } else {
                        col = D_800D6B60;
                        font = 1;
                    }
                    id = j + 0x9C;
                    text_draw_string(font, text_get_string(id), x, Y, col, 0x11);
                    strcpy(D_80054B6C, text_get_string(id));
                }
            } else {
                for (j = 0; j < arg0->item[i].cnt; j++) {
                    s32 id;

                    x += D_80049A00->w * 10 / 640 + text_measure_width(font, D_80054B6C);
                    if (arg0->item[i].val == j) {
                        col = D_800D6B5C;
                        font = 1;
                    } else {
                        col = D_800D6B60;
                        font = 1;
                    }
                    id = j != 0 ? j + 0xD8 : 0x9C;
                    text_draw_string(font, text_get_string(id), x, Y, col, 0x11);
                    strcpy(D_80054B6C, text_get_string(id));
                }
            }
            break;
        case 4:
            strcpy(D_80054B6C, text_get_string(arg0->item[i].id));
            x = X;
            text_draw_string(font, D_80054B6C, x, Y, col, 0x11);
            for (j = 0; j < arg0->item[i].cnt; j++) {
                s32 id;

                x += D_80049A00->w * 10 / 640 + text_measure_width(font, D_80054B6C);
                if (arg0->item[i].val == j) {
                    col = D_800D6B5C;
                    do { font = 1; } while (0);
                } else {
                    col = D_800D6B60;
                    do { font = 1; } while (0);
                }
                if (gfx_is_split_screen()) id = j + 0x9C; else { id = 0xA4; id -= j; } strcpy(D_80054B6C, text_get_string(id));
                text_draw_string(font, D_80054B6C, x, Y, col, 0x11);
            }
            break;
        case 5:
            if (arg0->item[i].val != 0) {
                text_draw_string(1, text_get_string(0x62), X, Y, D_800D6B64, 0x11);
            } else {
                text_draw_string(font, text_get_string(0x62), X, Y, col, 0x11);
            }
            break;
        default:
            text_draw_string(font, text_get_string(arg0->item[i].id), X, Y, col, 0x11);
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

/* menu_draw_pause_title - Draws the heading of the pause screens: the number of the player who paused, a thin divider and a title, plus a warning line if their controller is unplugged. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 unk38[1]; } Scr;
typedef struct { s16 x, y, w, h; } Rect;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_800D6B5C[];
extern u8 D_800D6B6C[];
extern u8 D_800D6B78;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, void *, s32);
void sprintf();
s32 pad_get_type(s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(void *, Rect *, void *, s32);
u8 race_get_current_turn(void);

void menu_draw_pause_title(void) {
    Rect r;
    s32 x;
    s32 n;

    x = D_80049A00->w * 31 / 640;
    n = D_800D6B78 + race_get_current_turn();
    sprintf(D_80054B6C, text_get_string(0x98), n + 1);
    text_draw_string(2, D_80054B6C, x, D_80049A00->h / 8, D_800D6B5C, 0x11);
    x += text_measure_width(2, D_80054B6C) + (D_80049A00->h * 10 / 480);
    r.x = x - 1;
    r.y = D_80049A00->h * 28 / 480;
    r.w = 1;
    r.h = D_80049A00->h * 45 / 480;
    gfx_draw_color_box(D_80049A00->unk38, &r, D_800D6B5C, 0);
    r.x++;
    gfx_draw_color_box(D_80049A00->unk38, &r, D_800D6B6C, 0);
    x += (D_80049A00->h * 10 / 480);
    text_draw_string(2, text_get_string(0x18), x, D_80049A00->h / 8, D_800D6B5C, 0x11);
    if (pad_get_type(D_800D6B78) == -1) {
        sprintf(D_80054B6C, text_get_string(0x97), D_800D6B78 + 1);
        text_draw_string(0, D_80054B6C, D_80049A00->w * 31 / 640, D_80049A00->h / 8 + 14, D_800D6B5C, 0x11);
    }
}

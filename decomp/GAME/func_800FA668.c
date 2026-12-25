/* menu_draw_knockout_quit_confirm - Draws the small confirm page of the knockout tournament screen: a heading and a list of choices, the selected one highlighted, each with a marker and thin lines between them. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { s32 p0; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
typedef struct { s32 p0, p4; u8 *text; s16 id; s16 pE; s32 p10; } Item;
typedef struct { s32 p0; s16 p4; s8 n, sel; Item it[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_800D7270[];
extern u8 D_800D7274[];
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);
Spr *menu_get_selected_line_picture(void);
Spr *menu_get_plain_line_picture(void);
#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)
#define ROW (i * 36 * D_80049A00->h / 480)

void menu_draw_knockout_quit_confirm(Menu *arg0) {
    Rect line;
    Rect dst = (Rect){W(100), H(209), menu_get_selected_line_picture()->r.w, menu_get_selected_line_picture()->r.h};
    s32 i;
    u8 *col;
    Spr *spr;

    text_draw_string(0, text_get_string(0x76), W(122), H(184), D_800D7270, 0x11);
    for (i = 0; i < arg0->n; i++) {
        dst.y = H(209) + ROW;
        if (arg0->sel == i) {
            col = D_800D7270;
            spr = menu_get_selected_line_picture();
        } else {
            col = D_800D7274;
            spr = menu_get_plain_line_picture();
        }
        text_draw_string(0, text_get_string(arg0->it[i].id), W(120), H(221) + ROW, col, 0x11);
        gfx_draw_picture_part(spr, &spr->r, &dst, col, 0, 0);
        if (i == 0 || arg0->sel == i) {
            line.x = W(99);
            line.y = H(198) + ROW;
            line.w = W(282);
            line.h = 1;
            gfx_draw_color_box(D_80049A00->env, &line, col, 0);
        }
        line.x = W(99);
        line.y = H(234) + ROW;
        line.w = W(282);
        line.h = 1;
        gfx_draw_color_box(D_80049A00->env, &line, col, 0);
    }
}

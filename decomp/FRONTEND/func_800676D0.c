/* menu_draw_option_list - Draws a vertical list of choices with a marker and a line for each, an optional title bar on top, the selected one highlighted and unavailable ones greyed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 *text; s32 id : 16; u32 f0 : 1; u32 on : 1; s32 pad[3]; } Item;
typedef struct { u8 pad0[6]; s8 n, sel; u8 pad8[8]; Item it[1]; } Menu;
typedef struct { u8 pad[4]; s16 w, h; u8 pad8[0x30]; u8 vp[4]; } Screen;
typedef struct { u8 pad[0x1C]; u8 r[4]; s16 w, h; } Img;
extern Screen *D_80049A00;
extern u8 D_80091974[], D_80091978[], D_8009197C[], D_80091980[], D_80091984[], D_80091988[], D_80091990[];
extern Rect D_8009AA90;
extern Img *D_8009ADF8, *D_8009ADFC;
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
u8 *text_get_string(s32);
void gfx_draw_color_box();
void gfx_draw_picture_part();
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define K (i + first - t)


void menu_draw_option_list(Menu *m, u8 *title, s32 y, s32 x, s32 first, u8 lit) {
    Rect a; 
    s32 cnt, tx;
    s32 t, i, u;
    s32 top, tt;
     u8 *col, *bar;
    Img *im;

    a = (Rect){W(0x64), 0, D_8009ADFC->w, D_8009ADFC->h};
     t = 0;
    cnt = 0;
     for (i = 0; i < m->n; i++) {
        if (m->it[i].on) cnt++;
    }
    if (x == -1) {
        tx = W(0x7A);
    } else {
        tx = W(0x7A) - W(0x18) + x;
        a.x = W(0x64) - W(0x18) + x;
    }
    if (title != 0) t = 1;
    if (y == -1) { tt = H(0x2E); y = (H(8) + tt + H(0x180)) / 2; }
    top = y - (cnt - first + t) * H(0x24) / 2;
    if (m->sel == first) bar = D_80091980;
    else bar = D_80091984;
    if (x == -1) D_8009AA90.x = W(0x63);
    else D_8009AA90.x = W(0x63) - W(0x18) + x;
    D_8009AA90.y = top;
    D_8009AA90.w = W(0x11A);
    D_8009AA90.h = 2;
    if (title != 0) D_8009AA90.y = top + H(0x24);
    gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, bar, 0);
    for (i = 0; i < cnt - first + t; i++) {
        a.y = top + i * H(0x24) + H(0x14) - D_8009ADFC->h / 2;
        if (title != 0 && i == 0) {
            D_8009AA90.y = top;
            D_8009AA90.h = H(0x24);
            gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, D_80091984, 1);
            text_draw_string(2, title, tx, D_8009AA90.y + H(0x18) + 7, D_80091990, 0x11);
            D_8009AA90.y = top + H(0x24);
            D_8009AA90.h = 2;
         } else if (m->it[K].on) {
            if (m->sel == K && lit) {
                col = D_80091974;
                gfx_draw_picture_part(D_8009ADFC, D_8009ADFC->r, &a, col, 0, 0);
            } else {
                if (m->it[K].f0 && lit) col = D_80091978;
                else col = D_8009197C;
                gfx_draw_picture_part(D_8009ADF8, D_8009ADF8->r, &a, col, 0, 0);
            }
            if (m->it[K].id == -1) text_draw_string(1, m->it[K].text, tx, D_8009AA90.y + H(0x18), col, 0x11);
            else text_draw_string(1, text_get_string(m->it[K].id), tx, D_8009AA90.y + H(0x18), col, 0x11);
            if (m->sel == K ||  m->sel == (u = t - 1, i + first - u)   ) bar = D_80091980;
            else if (m->it[K].f0) bar = D_80091984;
            else bar = D_80091988;
            D_8009AA90.y = top + (i + 1) * H(0x24);
            gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, bar, 0);
        }
    }
}

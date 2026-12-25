/* menu_draw_controller_options - Draws the three controller pages: choosing the first or second pad, its settings such as vibration, and the page showing which button does each of seven actions. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 *text; s32 id : 16; u32 f0 : 1; u32 on : 1; s16 kind; u8 n; u8 sel; s32 pad[2]; } Item;
typedef struct Menu { u8 *name; s16 id; s8 n, sel; struct Menu *parent; s32 pC; Item it[1]; } Menu;
typedef struct { u8 pad[4]; s16 w, h; u8 pad8[0x30]; u8 vp[4]; } Screen;
typedef struct { u8 pad[0x1C]; u8 r[4]; s16 w, h; } Img;
extern Screen *D_80049A00;
extern u8 D_80054B6C[], D_8005B37C[], D_8005B388[], D_8009A830[];
extern u8 D_80091974[], D_80091978[], D_8009197C[], D_80091980[], D_80091984[];
extern Rect D_8009AA90;
extern Img *D_8009ADF8, *D_8009ADFC;
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
void sprintf();
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box();
void gfx_draw_picture_part();
u8 *menu_get_button_name(s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_main_strip(Menu *, s32, s32);
s32 menu_draw_heading_trail(Menu *, s32, s32, s32, s32, s32, s32);
Menu *menu_get_main_page(void);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define TEXT(s) text_draw_string(1, s, W(0x7A), D_8009AA90.y + H(0x18), col, 0x11)

void menu_draw_controller_options(Menu *m) {
    Rect a;
    s32 top, x, y, i, t;
    u8 *col, *bar, *tc;

    a = (Rect){W(0x64), 0, D_8009ADFC->w, D_8009ADFC->h};
    t = H(0x2E);
    top = (H(8) + t + H(0x180)) / 2 - m->n * H(0x24) / 2;
    menu_draw_elapsed_time();
    x = W(0x18);
    y = H(0x2E) + 6;
    if (m->parent != 0 && m != menu_get_main_page()) x = menu_draw_heading_trail(m->parent, x, y, 0, 1, 0, -1);
    tc = D_80091974;
    if (m->name != 0) strcpy(D_80054B6C, m->name);
    else strcpy(D_80054B6C, text_get_string(m->id));
    menu_draw_path_step(x, y, tc, 1, D_80054B6C);
    if (m->sel == 0) bar = D_80091980;
    else bar = D_80091984;
    D_8009AA90.x = W(0x63);
    D_8009AA90.y = top;
    D_8009AA90.w = W(0x11A);
    D_8009AA90.h = 2;
    gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, bar, 0);
    for (i = 0; i < m->n; i++) {
        if (m->it[i].text != 0) strcpy(D_8009A830, m->it[i].text);
        else strcpy(D_8009A830, text_get_string(m->it[i].id));
        a.y = top + H(2) + i * H(0x24) + H(0x12) - D_8009ADFC->h / 2;
        if (m->sel == i) {
            col = D_80091974;
            gfx_draw_picture_part(D_8009ADFC, D_8009ADFC->r, &a, col, 0, 0);
        } else {
            if (!m->it[i].f0) col = D_8009197C;
            else col = D_80091978;
            gfx_draw_picture_part(D_8009ADF8, D_8009ADF8->r, &a, col, 0, 0);
        }
        switch (m->it[i].kind) {
        case 0:
            sprintf(D_80054B6C, text_get_string(0x64), i + 1);
            TEXT(D_80054B6C);
            break;
        case 1:
        case 2:
        case 3:
            sprintf(D_80054B6C, D_8005B37C, D_8009A830, text_get_string(m->it[i].sel == 0 ? 0x69 : 0x68));
            TEXT(D_80054B6C);
            break;
        case 4:
            sprintf(D_80054B6C, D_8005B37C, D_8009A830, text_get_string(m->it[i].sel == 0 ? 0x192 : 0x193));
            TEXT(D_80054B6C);
            break;
        case 5:
            sprintf(D_80054B6C, D_8005B37C, D_8009A830, text_get_string(m->it[i].sel == 0 ? 0x11C : 0x11D));
            TEXT(D_80054B6C);
            break;
        case 8:
            sprintf(D_80054B6C, D_8005B388, D_8009A830, menu_get_button_name(i));
            TEXT(D_80054B6C);
            break;
        case 9:
            sprintf(D_80054B6C, D_8005B388, D_8009A830, text_get_string(0x130));
            TEXT(D_80054B6C);
            break;
        case 12:
        default:
            TEXT(D_8009A830);
            break;
        }
        if (m->sel == i + 1 || m->sel == i) bar = D_80091980;
        else bar = D_80091984;
        D_8009AA90.y = top + (i + 1) * H(0x24);
        gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, bar, 0);
    }
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}

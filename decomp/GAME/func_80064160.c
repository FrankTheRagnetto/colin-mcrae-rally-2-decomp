/* menu_draw_custom_camera - Draws the pause page for the adjustable chase camera: the player's heading, four labelled sliders with a sliding block, the default and back lines, and the highlight on the chosen line. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 id : 16; u32 f0 : 1; u32 on : 1; s16 kind; u8 n; u8 sel; u8 pad[12]; } Item;
typedef struct { u8 pad0[6]; s8 n; s8 sel; u8 pad8[12]; Item it[1]; } Menu;
typedef struct { u8 pad[4]; s16 w, h; u8 pad8[0x30]; u8 vp[4]; } Screen;
typedef struct { u8 pad[0x1C]; u8 r[4]; s16 w, h; } Img;
extern Screen *D_80049A00;
extern u8 D_800D6B5C[], D_800D6B60[], D_800D6B64[], D_800D6B74[];
extern Img *D_800DA1F4, *D_800DA1F8;
s32 text_measure_width(u8, u8 *);
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
void text_set_unused_value(s32);
u8 *text_get_string(s32);
void gfx_draw_color_box();
void gfx_draw_picture_part();
void menu_draw_pause_title(void);
void gfx_draw_frame(Rect *, u8 *);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define Y (H(0xAA) + i * H(0x2A))

static __inline__ s32 ten(s32 v) { return v * 10; }


void menu_draw_custom_camera(Menu *m) {
    Rect a, b, unused;
    s32 i, big, f, g; 
    u8 *col;
    s32 q;

    a.x = 0;
    a.y = 0;
    a.w = D_80049A00->w;
    a.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->vp, &a, D_800D6B74, 0);
    menu_draw_pause_title();
    big = 0;
    a.x = W(0x6D);
    a.w = D_800DA1F4->w;
    a.h = D_800DA1F4->h;
    for (i = 0; i < m->n; i++) {
        if (m->it[i].id == 0x62) break;
        if (big < text_measure_width(1, text_get_string(m->it[i].id))) big = text_measure_width(1, text_get_string(m->it[i].id));
    }
    for (i = 0; i < m->n; i++) {
        if (m->sel == i) { col = D_800D6B5C; f = 1; }
        else { col = D_800D6B60; f = 1; }
         switch (m->it[i].kind) {
        case 0:
        case 1:
        case 2:
        case 3:
            text_draw_string(f, text_get_string(m->it[i].id), W(0x86), Y, col, 0x11);
            b.x = W(5) + W(0x86) + big;
            b.y = Y - H(0xE);
            b.w = m->it[i].n * ten(D_80049A00->w) / 640   + W(0xE) ;
            b.h = H(0x10);
            gfx_draw_frame(&b, col);
            q = W(5) + W(0x86) + big; b.x = q + m->it[i].sel * ten(D_80049A00->w) / 640 + W(2); 
            b.y = Y - H(0xC);
            b.w = W(0x17);
            b.h = H(0xE);
            gfx_draw_color_box(D_80049A00->vp, &b, col, 0);
             break;
        case 4:
            if (m->it[i].sel != 0) text_draw_string(1, text_get_string(0x62), W(0x86), Y, D_800D6B64, 0x11);
            else text_draw_string(f, text_get_string(0x62), W(0x86), Y, col, 0x11);
            break;
        default:
            text_draw_string(f, text_get_string(m->it[i].id), W(0x86), Y, col, 0x11);
            break;
        }
        a.y = Y - 8;
        if (m->sel == i) gfx_draw_picture_part(D_800DA1F4, D_800DA1F4->r, &a, D_800D6B5C, 0, 0);
        else gfx_draw_picture_part(D_800DA1F8, D_800DA1F8->r, &a, D_800D6B60, 0, 0);
    }
    text_set_unused_value(0);
}

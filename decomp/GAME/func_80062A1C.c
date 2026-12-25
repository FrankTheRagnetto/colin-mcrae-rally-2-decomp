/* menu_draw_pause_vibration - Draws the vibration page of the pause menu, with its two choices side by side and the current one highlighted. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 id : 16; u32 f0 : 1; u32 on : 1; s16 kind; u8 n; u8 sel; u8 pad[12]; } Item;
typedef struct { u8 pad0[6]; s8 n; s8 sel; u8 pad8[12]; Item items[1]; } Menu;
typedef struct { u8 pad[4]; s16 w, h; u8 pad8[0x30]; u8 vp[4]; } Screen;
typedef struct { u8 pad[0x1C]; u8 r[4]; u16 w, h; } Img;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_800D6B5C[], D_800D6B60[], D_800D6B74[];
extern Img *D_800DA1F4, *D_800DA1F8;
extern Rect D_800DA1FC;
void text_set_unused_value(s32);
void menu_draw_pause_title(void);
void gfx_draw_color_box();
void gfx_draw_picture_part();
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
s32 text_measure_width(u8, u8 *);
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);

void menu_draw_pause_vibration(Menu *arg0) {
    u8 *names[4];
    s32 a; s32 b; s32 two;
    u8 *s, *s2;
    s32 i, j;
    s32 x;
    u8 *col;
    Img *im;

    D_800DA1FC.x = 0;
    D_800DA1FC.y = 0;
    D_800DA1FC.w = D_80049A00->w;
    D_800DA1FC.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->vp, &D_800DA1FC, D_800D6B74, 0);
    gfx_draw_color_box(D_80049A00->vp, &D_800DA1FC, D_800D6B74, 0);
    menu_draw_pause_title();
    D_800DA1FC.x = D_80049A00->w * 0x6D / 640;
    D_800DA1FC.w = D_800DA1F4->w;
    D_800DA1FC.h = D_800DA1F4->h;
    for (i = 0; i < arg0->n; i++) {
        if (arg0->items[i].on) {
do { D_800DA1FC.y = D_80049A00->h * 0xAA / 480 + i * (D_80049A00->h * 0x36 / 480) - 8; } while (0);
            s = text_get_string(arg0->items[i].id);
            s2 = text_get_string(arg0->items[i].id + 1);
            if (arg0->sel == i) {
                col = D_800D6B5C;
                im = D_800DA1F4;
                a = 1;
                b = 0;
            } else {
                col = D_800D6B60;
                im = D_800DA1F8;
                a = 1;
                b = 0;
            }
            gfx_draw_picture_part(im, im->r, &D_800DA1FC, D_800D6B60, 0, 0);
            if (arg0->items[i].kind == 0) {
                two = 1;
                for (j = 0; j < arg0->items[i].n; j++) names[j] = text_get_string(j + 0x9C);
            } else {
                two = 0;
                names[0] = text_get_string(arg0->items[i].id); 
            }
            strcpy(D_80054B6C, text_get_string(arg0->items[i].id));
x = D_80049A00->w * 0x86 / 640;
text_draw_string(a, s, x, D_80049A00->h * 0xAA / 480 + i * (D_80049A00->h * 0x36 / 480), col, 0x11);
            if ((u8)two) {
do { text_draw_string(b, s2, x, D_80049A00->h * 0xAA / 480 + D_80049A00->h * 0x11 / 480 + i * (D_80049A00->h * 0x36 / 480), col, 0x11); } while (0);
            }
            for (j = 0; j < arg0->items[i].n; j++) {
                if (arg0->items[i].sel == j) {
                    col = D_800D6B5C;
                    a = 1;
                } else {
                    col = D_800D6B60;
                    a = 1;
                }
x += D_80049A00->w * 10 / 640 + text_measure_width(a, D_80054B6C);
if (x == i) b = 5;
text_draw_string(a, names[j], x, D_80049A00->h * 0xAA / 480 + i * (D_80049A00->h * 0x36 / 480), col, 0x11);
                strcpy(D_80054B6C, names[j]);
            }
        }
    }
    text_set_unused_value(0);
}

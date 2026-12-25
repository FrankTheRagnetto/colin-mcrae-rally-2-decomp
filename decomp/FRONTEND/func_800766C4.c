/* menu_draw_screen_position - Draws the page for centring the picture on the television: a bracket in each corner of the screen and a line of instructions in the middle, while the pad moves the picture. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern Rect D_8005B334;
extern Rect D_8005B33C;
extern Col D_8005B344;
extern u8 D_80091974[];
void text_swap_button_names(u8 *, s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, Col *, s32);
s32 menu_get_active_pad(void);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);

void menu_draw_screen_position(void) {
    Rect a = D_8005B334;
    Rect b = D_8005B33C;
    Col c = D_8005B344;

    a.x = b.x = 0x18;
    a.y = b.y = 0x20;
    gfx_draw_color_box(D_80049A00->list, &a, &c, 0);
    gfx_draw_color_box(D_80049A00->list, &b, &c, 0);
    b.x = D_80049A00->w - 0x18;
    a.x = b.x - a.w + b.w;
    a.y = b.y = 0x20;
    gfx_draw_color_box(D_80049A00->list, &a, &c, 0);
    gfx_draw_color_box(D_80049A00->list, &b, &c, 0);
    a.x = b.x = 0x18;
    a.y = D_80049A00->h - 0x20;
    b.y = a.y - b.h + a.h;
    gfx_draw_color_box(D_80049A00->list, &a, &c, 0);
    gfx_draw_color_box(D_80049A00->list, &b, &c, 0);
    b.x = D_80049A00->w - 0x18;
    a.x = b.x - a.w + b.w;
    a.y = D_80049A00->h - 0x20;
    b.y = a.y - b.h + a.h;
    gfx_draw_color_box(D_80049A00->list, &a, &c, 0);
    gfx_draw_color_box(D_80049A00->list, &b, &c, 0);
    sprintf(D_80054B6C, text_get_string(0x12A));
    text_swap_button_names(D_80054B6C, menu_get_active_pad());
    text_draw_string(1, D_80054B6C, D_80049A00->w / 2, D_80049A00->h / 2, D_80091974, 0x12);
}

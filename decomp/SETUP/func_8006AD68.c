/* menu_draw_setup_slider - Draws the slider under a car set-up choice: the bar, an outline where the setting was, a blinking marker where the player is moving it, and the words at each end. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 a[3]; u8 b; u8 c[0x10]; } Item;
typedef struct { u8 pad[0x18]; Item e[1]; } Menu;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B524[];
extern Col D_80075D98;
extern Col D_80075D9C;
extern Col D_80075DA4;
extern Col D_80075DDC;
extern Rect D_8007C11C;
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
s32 menu_find_line_index(void *, s32);
u32 sys_get_clock_hundredths(void);
s32 menu_get_original_setup_item(s32, s32);
s32 menu_get_service_player(void);
Menu *menu_service_get_main(void);
Menu *menu_service_get_setup_page(void);
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void sprintf();

#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)

static inline void Frame(Col *c) {
    Rect t;

    t.x = D_8007C11C.x;
    t.w = D_8007C11C.w;
    t.h = 2;
    t.y = D_8007C11C.y;
    gfx_draw_color_box(&D_80049A00->f38, &t, c, 1);
    t.y = D_8007C11C.y + D_8007C11C.h - 2;
    gfx_draw_color_box(&D_80049A00->f38, &t, c, 1);
    t.y = D_8007C11C.y;
    t.h = D_8007C11C.h;
    t.w = 2;
    t.x = D_8007C11C.x;
    gfx_draw_color_box(&D_80049A00->f38, &t, c, 1);
    t.x = D_8007C11C.x + D_8007C11C.w - 2;
    gfx_draw_color_box(&D_80049A00->f38, &t, c, 1);
}

void menu_draw_setup_slider(s32 arg0, u8 arg1) {
    s32 kind = menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 1)].b;
    s32 x = W(28);
    s32 i;
    s32 n;
    s32 left;
    Col *col;

    D_8007C11C.x = x;
    D_8007C11C.y = H(0x160) - 10;
    D_8007C11C.w = W(0x147);
    D_8007C11C.h = H(0xD);
    if (arg1) {
        col = &D_80075D98;
    } else {
        col = &D_80075DA4;
    }
    gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, &D_80075DDC, 1);
    if (arg1 && !(sys_get_clock_hundredths() / 20 & 1)) {
        D_8007C11C.x -= 3;
        D_8007C11C.w += 6;
        D_8007C11C.y -= 3;
        if (kind == 0) {
            D_8007C11C.h = H(0x18E) - 10 - D_8007C11C.y;
        } else {
            D_8007C11C.h = H(0x181) - 10 - D_8007C11C.y;
        }
        Frame(&D_80075D98);
    }
    n = menu_get_original_setup_item(menu_get_service_player(), kind);
    switch (kind) {
    case 0:
        if (n == 6) {
            D_8007C11C.x = W(0x151);
        } else {
            D_8007C11C.x = (n * 6180 / 120 + 28) * D_80049A00->w / 640;
        }
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (arg1) {
            Frame(&D_80075DA4);
        }
        if (menu_service_get_setup_page()->e[0].b == 6) {
            D_8007C11C.x = W(0x151);
        } else {
            D_8007C11C.x = (menu_service_get_setup_page()->e[0].b * 6180 / 120 + 28) * D_80049A00->w / 640;
        }
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (!arg1 || !(sys_get_clock_hundredths() / 20 & 1)) {
            gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, col, 1);
        }
        D_8007C11C.w = 2;
        D_8007C11C.h = H(0x1A);
        D_8007C11C.y = H(0x16F) - 10;
        for (i = 0; i < 7; i++) {
            if (i == 0) {
                x = W(28);
                sprintf(D_80054B6C, D_8005B524, text_get_string(0x41));
                text_draw_string(5, D_80054B6C, x, H(0x16C) - 10, &D_80075D9C, 9);
            } else if (i == 6) {
                x = W(0x163);
                sprintf(D_80054B6C, D_8005B524, text_get_string(0x40));
                text_draw_string(5, D_80054B6C, x, H(0x16C) - 10, &D_80075D9C, 12);
            } else {
                x = (i * 6180 / 120 + 37) * D_80049A00->w / 640;
                sprintf(D_80054B6C, D_8005B524, text_get_string(i % 2 + 0x41));
                text_draw_string(5, D_80054B6C, x, H(0x16C) - 10, &D_80075D9C, 10);
            }
            if (i / 2 * 2 == i - 1) {
                if (i > 0) {
                    left = x + text_measure_width(5, D_80054B6C) / 2;
                }
                x -= W(0x1A);
                text_draw_string(5, text_get_string(i / 2 + 0x3D), x, H(0x179) - 10, &D_80075D9C, 10);
            }
            if (!(i & 1) && i > 0) {
                if (i == 6) {
                    x -= text_measure_width(5, D_80054B6C);
                } else {
                    x -= text_measure_width(5, D_80054B6C) / 2;
                }
                x += left;
                x /= 2;
                D_8007C11C.x = x;
                gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, &D_80075DA4, 1);
            }
        }
        break;
    case 1:
        if (n == 4) {
            D_8007C11C.x = W(0x151);
        } else {
            D_8007C11C.x = (n * 7725 / 100 + 28) * D_80049A00->w / 640;
        }
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (arg1) {
            Frame(&D_80075DA4);
        }
        if (menu_service_get_setup_page()->e[0].b == 4) {
            D_8007C11C.x = W(0x151);
        } else {
            D_8007C11C.x = (menu_service_get_setup_page()->e[0].b * 7725 / 100 + 28) * D_80049A00->w / 640;
        }
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (!arg1 || !(sys_get_clock_hundredths() / 20 & 1)) {
            gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, col, 1);
        }
        text_draw_string(5, text_get_string(0xC5), W(28), H(0x16C) - 10, &D_80075D9C, 9);
        text_draw_string(5, text_get_string(0xC6), W(0x163), H(0x16C) - 10, &D_80075D9C, 12);
        break;
    case 2:
        D_8007C11C.x = (n * 309 / 100 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (arg1) {
            Frame(&D_80075DA4);
        }
        D_8007C11C.x = (menu_service_get_setup_page()->e[0].b * 309 / 10 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (!arg1 || !(sys_get_clock_hundredths() / 20 & 1)) {
            gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, col, 1);
        }
        text_draw_string(5, text_get_string(0xC7), W(28), H(0x16C) - 10, &D_80075D9C, 9);
        text_draw_string(5, text_get_string(0xC8), W(0x163), H(0x16C) - 10, &D_80075D9C, 12);
        break;
    case 3:
        D_8007C11C.x = (n * 309 / 100 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (arg1) {
            Frame(&D_80075DA4);
        }
        D_8007C11C.x = (menu_service_get_setup_page()->e[0].b * 309 / 10 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (!arg1 || !(sys_get_clock_hundredths() / 20 & 1)) {
            gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, col, 1);
        }
        text_draw_string(5, text_get_string(0xCA), W(28), H(0x16C) - 10, &D_80075D9C, 9);
        text_draw_string(5, text_get_string(0xC9), W(0x163), H(0x16C) - 10, &D_80075D9C, 12);
        break;
    case 4:
        D_8007C11C.x = (n * 309 / 100 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (arg1) {
            Frame(&D_80075DA4);
        }
        D_8007C11C.x = (menu_service_get_setup_page()->e[0].b * 309 / 10 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (!arg1 || !(sys_get_clock_hundredths() / 20 & 1)) {
            gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, col, 1);
        }
        text_draw_string(5, text_get_string(0xCA), W(28), H(0x16C) - 10, &D_80075D9C, 9);
        text_draw_string(5, text_get_string(0xC9), W(0x163), H(0x16C) - 10, &D_80075D9C, 12);
        break;
    case 6:
        D_8007C11C.x = (n * 309 / 100 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (arg1) {
            Frame(&D_80075DA4);
        }
        D_8007C11C.x = (menu_service_get_setup_page()->e[0].b * 309 / 10 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (!arg1 || !(sys_get_clock_hundredths() / 20 & 1)) {
            gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, col, 1);
        }
        text_draw_string(5, text_get_string(0xCE), W(28), H(0x16C) - 10, &D_80075D9C, 9);
        text_draw_string(5, text_get_string(0xCD), W(0x163), H(0x16C) - 10, &D_80075D9C, 12);
        break;
    case 5:
        D_8007C11C.x = (n * 309 / 100 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (arg1) {
            Frame(&D_80075DA4);
        }
        D_8007C11C.x = (menu_service_get_setup_page()->e[0].b * 309 / 10 + 28) * D_80049A00->w / 640;
        D_8007C11C.y = H(0x160) - 9;
        D_8007C11C.w = W(0x12);
        D_8007C11C.h = H(0xD) - 2;
        if (!arg1 || !(sys_get_clock_hundredths() / 20 & 1)) {
            gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, col, 1);
        }
        text_draw_string(5, text_get_string(0xCB), W(28), H(0x16C) - 10, &D_80075D9C, 9);
        text_draw_string(5, text_get_string(0xCC), W(0x163), H(0x16C) - 10, &D_80075D9C, 12);
        break;
    }
}

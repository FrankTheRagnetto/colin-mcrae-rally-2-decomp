/* menu_draw_service_header - Draws the top bar of the service area: the page names with the current one lit and fading during a change, then the player number and driver name. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { s32 f0; s16 id; u8 p[14]; } I;
typedef struct { u8 *str; s16 id; s8 count, sel; s32 alt, uC; I it[1]; } M;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B544[];
extern u8 D_8005B54C[];
extern Col D_8005B574;
extern Col D_80075D98;
extern Col D_80075D9C;
extern Col D_80075DA4;
extern s32 D_80077B80;
extern Rect D_8007C11C;
s32 race_get_game_mode(void);
u8 *race_get_player_driver_name(s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
s32 menu_get_service_player(void);
s32 menu_get_page_change_time(void);
s32 menu_get_service_page(void);
s32 menu_get_page_fade_state(s32);
M *menu_service_get_main(void);
Col *menu_get_highlight_color(void);
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void text_draw_highlight_sweep(s32, s32, s32, u8 *, s16, s16, Col *, Col *, s32);
void sprintf();

void menu_draw_service_header(u8 arg0) {
    s32 x = D_80049A00->w * 28 / 640;
    Col c = D_8005B574;
    Col col;
    s32 i, a, b, st, t;
    u8 *s;

    if (arg0) {
        col = D_80075D98;
    } else {
        col = *menu_get_highlight_color();
    }
    st = menu_get_page_fade_state(menu_get_service_page());
    D_8007C11C.w = 2;
    D_8007C11C.h = D_80049A00->h / 20;
    D_8007C11C.y = D_80049A00->h * 28 / 480 + 6;
    t = menu_get_page_change_time();
    switch (st) {
    case 1:
        c.r = col.r;
        c.g = col.g;
        c.b = col.b;
        break;
    case 0: {
        s32 k;
        k = 0x10000 - math_div_fixed(0x10000 - (t << 16), 0x10000);
        c.r = (math_mul_fixed(col.r << 16, k) + math_mul_fixed(D_80075D9C.r << 16, 0x10000 - k)) >> 16;
        c.g = (math_mul_fixed(col.g << 16, k) + math_mul_fixed(D_80075D9C.g << 16, 0x10000 - k)) >> 16;
        c.b = (math_mul_fixed(col.b << 16, k) + math_mul_fixed(D_80075D9C.b << 16, 0x10000 - k)) >> 16;
        break; }
    case 2: {
        s32 k, inv;
        k = 0x10000 - math_div_fixed(0x10000 - (t << 16), 0x10000);
        inv = 0x10000 - k;
        c.r = (math_mul_fixed(D_80075D9C.r << 16, k) + math_mul_fixed(col.r << 16, inv)) >> 16;
        c.g = (math_mul_fixed(D_80075D9C.g << 16, k) + math_mul_fixed(col.g << 16, inv)) >> 16;
        c.b = (math_mul_fixed(D_80075D9C.b << 16, k) + math_mul_fixed(col.b << 16, inv)) >> 16;
        break; }
    }
    for (i = 0; i < menu_service_get_main()->count; i++) {
        a = menu_get_service_page();
        b = menu_get_service_page();
        if ((u8)race_get_game_mode() && i == 4) a--;
        if ((u8)race_get_game_mode() && i == 3) b--;
        if (a == i) {
            text_draw_highlight_sweep(6, 0, 4, text_get_string(menu_service_get_main()->it[i].id), x, D_80049A00->h * 44 / 480 + 6, &col, &D_80075D9C, 0x11);
        } else {
            text_draw_string(4, text_get_string(menu_service_get_main()->it[i].id), x, D_80049A00->h * 44 / 480 + 6, &D_80075D9C, 0x11);
        }
        x += text_measure_width(0, text_get_string(menu_service_get_main()->it[i].id));
        x += text_measure_width(0, D_8005B54C);
        D_8007C11C.x = x;
        if (i != menu_service_get_main()->count - 1) {
            if (a == i || b == i + 1) gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, &col, 1); else gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, &D_80075DA4, 1);
        }
        { s32 z = x + 2; x = z + text_measure_width(0, D_8005B54C); }
    }
    x = D_80077B80 * D_80049A00->w / 640;
    s = text_get_string(0x4A);
    sprintf(D_80054B6C, D_8005B544, s, menu_get_service_player() + 1);
    text_draw_string(4, D_80054B6C, x, D_80049A00->h * 44 / 480 + 6, &D_80075D9C, 0x11);
    x += text_measure_width(0, D_80054B6C);
    x += text_measure_width(0, D_8005B54C);
    D_8007C11C.x = x;
    gfx_draw_color_box(&D_80049A00->f38, &D_8007C11C, &D_80075DA4, 1);
    x += 2 + text_measure_width(0, D_8005B54C);
    text_draw_string(4, race_get_player_driver_name((u8)menu_get_service_player()), x, D_80049A00->h * 44 / 480 + 6, &D_80075D9C, 0x11);
}

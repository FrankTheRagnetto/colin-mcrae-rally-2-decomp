/* menu_draw_service_item_details - Draws the box about the highlighted repair or set-up item: picture, minutes it costs, four lines of description and, for repairs, a damage bar. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { Col c[3]; } Cols;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 p[0x1C]; Rect r; } Tex;
typedef struct { u8 a[3]; u8 b; u8 c[0x10]; } Item;
typedef struct { u8 pad[0x18]; Item e[1]; } Menu;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B504[];
extern Cols D_8005B518;
extern u8 D_8005B524[];
extern u8 D_8005B528[];
extern u8 D_8005B52C[];
extern Col D_80075D94;
extern Col D_80075D98;
extern Col D_80075D9C;
extern Col D_80075DA4;
extern Col D_80075DAC;
extern Col D_80075DD4;
extern Col D_80075DD8;
extern s32 D_80077BA0[];
extern Rect D_8007C11C;
extern Tex *D_8007C180[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
s32 text_get_language(void);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, Col *, s32, s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
s32 menu_find_line_index(void *, s32);
u32 sys_get_clock_hundredths(void);
s32 car_get_repair_damage_percent(s32, s32, s32);
s32 menu_get_repair_time(s32);
s32 menu_get_service_player(void);
void gfx_draw_three_colour_bar(Rect *, s32, s32, Cols *);
void gfx_draw_box_outline(Rect *, Col *);
s32 menu_get_setup_line_part(s32);
s32 menu_get_repair_line_part(s32);
s32 menu_service_is_warning_lit(void);
Menu *menu_service_get_main(void);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, Col *, Col *, s32);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define R D_8007C11C
#define SEL(n) (menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), n)].b)

#define CL if (t < 0) t = 0; else if (t > 0x10000) t = 0x10000; a = math_mul_fixed(t, 0x1350000); a += 0x1C0000; R.x = (a >> 16) * D_80049A00->w / 640;
static __inline__ s32 Clamp(s32 t) {
    if (t < 0) t = 0; else if (t > 0x10000) t = 0x10000;
    return t;
}

void menu_draw_service_item_details(u8 arg0) {
    Cols cols = D_8005B518;
    s32 x, y, i, sel, t, base;
    s32 k;

    R.x = W(28);
    R.y = H(255) - 10;
    R.w = W(201);
    R.h = H(93);
    gfx_draw_color_box(&D_80049A00->f38, &R, &D_80075DD4, 1);
    R.x += R.w;
    R.h = R.y + R.h;
    R.y = H(298) - 10;
    R.w = W(126);
    R.h -= R.y;
    gfx_draw_color_box(&D_80049A00->f38, &R, &D_80075DD8, 1);
    x = R.w / 2 + R.x;
    y = H(292) - 10;
    if (arg0) {
        sprintf(D_80054B6C, D_8005B524, text_get_string(0x130));
    } else {
        sprintf(D_80054B6C, D_8005B524, text_get_string(0x131));
    }
    if ((u8)text_get_language() == 1) {
        x = R.x + 4;
    } else {
        x -= text_measure_width(5, D_80054B6C) / 2;
    }
    text_draw_string(5, D_80054B6C, x, y, &D_80075D9C, 0x11);
    if (arg0) {
        k = menu_get_repair_line_part(SEL(2));
    } else {
        k = menu_get_setup_line_part(SEL(1));
    }
    if (D_8007C180[k]) {
        R = D_8007C180[k]->r;
        R.x = W(33);
        R.y = H(301) - 10;
        R.y -= D_8007C180[k]->r.h / 2;
        gfx_draw_picture_part(D_8007C180[k], &D_8007C180[k]->r, &R, &D_80075D98, 0, 0);
    }
    if (arg0) {
        s32 a;
        R.x = W(28);
        R.y = H(352) - 10;
        R.w = W(327);
        R.h = H(13);
        gfx_draw_three_colour_bar(&R, 1, 0x15, &cols);
        sprintf(D_80054B6C, D_8005B528);
        text_draw_string(4, D_80054B6C, R.x, H(380) - 10, &D_80075D9C, 0x11);
        sprintf(D_80054B6C, D_8005B52C);
        text_draw_string(4, D_80054B6C, R.x + R.w, H(380) - 10, &D_80075D9C, 0x14);
        text_draw_string(5, text_get_string(0xF5), R.x + R.w / 2, H(380) - 10, &D_80075D9C, 0x12);
        sel = SEL(2);
        t = math_div_fixed(car_get_repair_damage_percent(menu_get_service_player(), menu_get_repair_line_part(sel), 1) << 16, 0x640000);
        CL
        R.y = H(352) - 9;
        R.w = W(18);
        R.h = H(13) - 2;
        gfx_draw_box_outline(&R, &D_80075DA4);
        t = math_div_fixed(car_get_repair_damage_percent(menu_get_service_player(), menu_get_repair_line_part(sel), 0) << 16, 0x640000);
        CL
        R.y = H(352) - 9;
        R.w = W(18);
        R.h = H(13) - 2;
        if (!(sys_get_clock_hundredths() / 20 & 1)) {
            gfx_draw_color_box(&D_80049A00->f38, &R, &D_80075D98, 1);
        }
        sel = menu_get_repair_line_part(sel);
        t = menu_get_repair_time(sel);
        base = 12;
    } else {
        base = 0xA9;
        sel = SEL(1);
        t = D_80077BA0[sel] * 6000;
    }
    y = sel / 480;
    sprintf(D_80054B6C, D_8005B504, t / 6000, t / 100 - t / 6000 * 60);
    if ((u8)menu_service_is_warning_lit()) {
        text_draw_string(3, D_80054B6C, W(292), H(336) - 10, &D_80075D94, 0x12);
    } else {
        text_draw_string(3, D_80054B6C, W(292), H(336) - 10, &D_80075D98, 0x12);
    }
    x = W(28);
    y = 0x19A;
    for (i = 0; i < 4; i++) {
        text_draw_typed(5, 5, 1, text_get_string(base + sel * 4 + i), x, y * D_80049A00->h / 480 - 10, &D_80075D9C, &D_80075DAC, 0x11);
        y += 14;
    }
}

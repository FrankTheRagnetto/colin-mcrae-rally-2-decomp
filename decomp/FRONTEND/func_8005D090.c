/* menu_draw_calibration - Draws the calibration page: the instruction for the current of five steps and a bar with a marker that follows the control being measured. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
extern G *D_80049A00;
extern Col D_8005AE10;
extern Col D_8005AE14;
extern Col D_8005AE18;
extern Col D_8005AE1C;
extern s32 D_80090948;
extern s32 D_80090978;
extern u8 D_8009097C;
extern Col D_80090A94;
s32 math_mul_fixed(s32, s32);
void sys_fill_memory(void *, s32, s32);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void menu_draw_elapsed_time(void);
#define CLAMP(v) ((v) < 0 ? 0 : (v) > 0x10000 ? 0x10000 : (v))

void menu_draw_calibration(void) {
    s32 cx = D_80049A00->w / 2;
    Rect full = {80, 260, D_80049A00->w - 160, 56};
    Rect r;
    Col black;
    Col c1;
    Col c2;
    Col c3;
    Col c4;
    u8 *str;
    s32 a = 0;
    s32 b;

    sys_fill_memory(&r, 0, 8);
    sys_fill_memory(&black, 0, 4);
    black.a = 0xFF;
    c1 = D_8005AE10;
    c2 = D_8005AE14;
    c3 = D_8005AE18;
    c4 = D_8005AE1C;
    b = 0;
    menu_draw_elapsed_time();
    switch (D_80090948) {
    case 0:
        b = 0x8000;
        a = D_80090978 / 2 + b;
        str = text_get_string(0x15E);
        break;
    case 1:
        b = 0x8000;
        a = D_80090978 / 2 + b;
        str = text_get_string(0x15F);
        break;
    case 2:
        b = 0x8000;
        a = D_80090978 / 2 + b;
        str = text_get_string(0x160);
        break;
    case 3:
        b = 0;
        a = D_80090978;
        str = text_get_string(0x161);
        break;
    case 4:
        b = 0;
        a = D_80090978;
        str = text_get_string(0x162);
        break;
    default:
        str = 0;
        break;
    }
    text_draw_string(1, str, cx, 0xB4, &D_80090A94, 10);
    a = CLAMP(a);
    b = CLAMP(b);
    r.x = full.x;
    r.y = full.y;
    r.w = full.w;
    r.h = full.h;
    gfx_draw_color_box(&D_80049A00->f38, &r, &c2, 0);
    r.x += 2;
    r.y += 2;
    r.w -= 4;
    r.h -= 4;
    gfx_draw_color_box(&D_80049A00->f38, &r, &black, 0);
    if (b < a) {
        r.x = full.x + math_mul_fixed(b, full.w);
        r.w = full.x + math_mul_fixed(a, full.w) - r.x;
    } else {
        r.x = full.x + math_mul_fixed(a, full.w);
        r.w = full.x + math_mul_fixed(b, full.w) - r.x;
    }
    r.x += 2;
    r.w -= 4;
    if (D_8009097C) {
        gfx_draw_color_box(&D_80049A00->f38, &r, &c4, 0);
    } else {
        gfx_draw_color_box(&D_80049A00->f38, &r, &c3, 0);
    }
    r.x = full.x + math_mul_fixed(a, full.w) - 6;
    r.y = full.y;
    r.w = 8;
    r.h = full.h;
    gfx_draw_color_box(&D_80049A00->f38, &r, &black, 0);
    r.x += 2;
    r.y += 2;
    r.w -= 4;
    r.h -= 4;
    gfx_draw_color_box(&D_80049A00->f38, &r, &c1, 0);
}

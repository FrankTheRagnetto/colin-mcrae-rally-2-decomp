/* menu_draw_knockout_board_menu - Draws the knockout tournament board with its menu, whose first line changes with the step (for example naming the match number); the text types itself in letter by letter. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { s32 p0; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
typedef struct { s32 p0; s16 p4; s8 n, sel; } Menu;
typedef struct { u32 a : 3; u32 kind : 3; u32 b : 6; u32 idx : 4; u32 c : 6; u32 b22 : 1; u32 d : 9; } Cup;
extern Scr *D_80049A00;
extern s8 D_80054B6C[];
extern u32 D_800D725C;
extern Col D_800D7270;
extern Col D_800D7274;
extern u8 D_800E18FB;
extern s32 D_800E1900;
s32 math_mul_fixed(s32, s32);
s32 text_measure_width(s32, s8 *);
void text_draw_string(s32, s8 *, s16, s16, Col *, s32);
void text_set_unused_value(s32);
Cup *race_get_knockout_bracket(void);
void sprintf(s8 *, u8 *, ...);
u8 *text_get_string(s32);
s32 strlen(s8 *);
void gfx_draw_color_box(u8 *, Rect *, Col *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, Col *, s32, s32);
u8 menu_is_slide_running(u8 *);
Spr *menu_get_selected_line_picture(void);
Spr *menu_get_plain_line_picture(void);
void menu_draw_knockout_bracket(void);
#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)
#define ROW (i * 36 * D_80049A00->h / 480)
#define LINE(Y) \
    if (menu_is_slide_running(&D_800E18FB)) { \
        SET(Y) \
        grow(D_80049A00->env, &r, col, 0); \
    } else { \
        SET(Y) \
        gfx_draw_color_box(D_80049A00->env, &r, col, 0); \
    }
#define SET(Y) r.x = W(99); r.y = Y; r.w = W(282); r.h = 1;

static inline void grow(u8 *env, Rect *r, Col *col, s32 f) {
    Rect l;
    l.x = r->x;
    l.y = r->y;
    l.w = math_mul_fixed(r->w << 16, D_800E1900) >> 16;
    l.h = r->h;
    gfx_draw_color_box(env, &l, col, f);
}

static inline void type(s32 font, s8 *str, s32 x, s32 y, Col *col, s32 fl) {
    s32 p = D_800E1900;
    s32 n = strlen(str);
    s32 j, k;
    Col c;

    k = math_mul_fixed(n << 16, p) >> 16;
    for (j = 0; j < k; j++) {
        if (str[j] == ' ' && k < n) k++;
        D_80054B6C[j] = str[j];
    }
    D_80054B6C[k] = 0;
    text_draw_string(font, D_80054B6C, x, y, col, fl);
    if (k < n) {
        x += text_measure_width(font, D_80054B6C);
        D_80054B6C[0] = str[k];
        D_80054B6C[1] = 0;
        c = *col;
        text_draw_string(font, D_80054B6C, x, y, &c, fl);
    }
}

void menu_draw_knockout_board_menu(Menu *m) {
    Rect dst = (Rect){W(100), 0, menu_get_selected_line_picture()->r.w, menu_get_selected_line_picture()->r.h};
    s32 y0 = H(380);
    Cup *cup = race_get_knockout_bracket();
    s32 i, y;
    Rect r;
    Col *col;
    Spr *spr;
    u8 show;

    for (i = 0; i < m->n; i++) {
        dst.y = y0 + i * H(36) + D_80049A00->h / 24 - menu_get_selected_line_picture()->r.h / 2;
        y = y0 + i * H(36) + H(20) - menu_get_selected_line_picture()->r.h / 2 * D_80049A00->h / 480 + H(14);
        if (m->sel == i) {
            col = &D_800D7270;
            spr = menu_get_selected_line_picture();
        } else {
            col = &D_800D7274;
            spr = menu_get_plain_line_picture();
        }
        show = 1;
        switch (D_800D725C) {
        case 1:
            if (i == 0) sprintf(D_80054B6C, text_get_string(0x77));
            else sprintf(D_80054B6C, text_get_string(0x78));
            break;
        case 2:
            if (i == 0) sprintf(D_80054B6C, text_get_string(0x79), cup->idx + 1);
            else sprintf(D_80054B6C, text_get_string(0x78));
            break;
        case 5:
            if (i == 0) sprintf(D_80054B6C, text_get_string(0x7A), cup->idx + 1);
            else sprintf(D_80054B6C, text_get_string(0x78));
            if (!cup->b22 && cup->kind != 4) show = 0;
            break;
        default:
            show = 0;
            break;
        }
        if (show) {
            if (i == 0 || m->sel == i) {
                LINE(y0 + ROW)
            }
            if (menu_is_slide_running(&D_800E18FB)) {
                gfx_draw_picture_part(spr, &spr->r, &dst, col, 0, 0);
                type(0, D_80054B6C, W(122), y, col, 0x21);
            } else {
                gfx_draw_picture_part(spr, &spr->r, &dst, col, 0, 0);
                text_draw_string(0, D_80054B6C, W(122), y, col, 0x21);
            }
            LINE(y0 + H(36) + ROW)
        }
    }
    text_set_unused_value(0);
    menu_draw_knockout_bracket();
}

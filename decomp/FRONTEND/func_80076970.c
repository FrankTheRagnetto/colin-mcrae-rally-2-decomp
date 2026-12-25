/* menu_draw_knockout_setup - Draws the set-up page of the knockout tournament: level of the computer drivers (or none), number of rounds, which special stage is used, then the last two lines to go on or leave. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 p[0x1C]; Rect r; } Tex;
typedef struct { s32 f0; s16 id; u16 flags; s16 v; u8 n, sel; s32 fC, f10; } I;
typedef struct { u8 *str; s16 id; s8 count, sel; s32 alt, uC; I it[1]; } M;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B298[];
extern u8 D_8005B2D8[];
extern u8 D_8005B354[];
extern Col D_80091974;
extern Col D_80091978;
extern Col D_8009197C;
extern Col D_80091980;
extern Col D_80091984;
extern Rect D_8009AA90;
extern u8 D_8009ACF8[];
extern Tex *D_8009ADF8;
extern Tex *D_8009ADFC;
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, Col *, s32, s32);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void sprintf();
s32 menu_draw_path_step(s32, s32, Col *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
u8 menu_is_solo_challenge(void);
s32 menu_get_challenge_min_offset(void);
#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)

void menu_draw_knockout_setup(M *arg0) {
    u8 *s[3];
     Rect dst, t;
    s32 x, y, i, k, y0, w1;
    u8 last;
    Col *col, *c, *kc;
    u8 **p;
    t.x = W(100); t.y = 0; t.w = D_8009ADFC->r.w; t.h = D_8009ADFC->r.h; dst = t;

    { G *g2 = D_80049A00; D_8009AA90.x = g2->w * 440 / 640; }
    D_8009AA90.h = H(100);
    D_8009AA90.y = (H(56) + H(374)) / 2 - D_8009AA90.h / 2;
    D_8009AA90.w = W(160);
    menu_draw_elapsed_time();
    s[0] = text_get_string(0xD0);
    s[1] = text_get_string(0xE);
    s[2] = text_get_string(0x65);
    p = s;
    k = W(24); y = H(46) + 6; x = k;
    for (k = 0; k < 3; k++) {
        last = k == 2;
        kc = last ? &D_80091974 : &D_80091978;
        strcpy(D_8009ACF8, p[k]);
        x = menu_draw_path_step(x, y, kc, last, D_8009ACF8);
    }
    y0 = (H(56) + H(374)) / 2 - arg0->count * H(36) / 2;
    c = arg0->sel == 0 ? &D_80091980 : &D_80091984;
    D_8009AA90.x = W(99);
    D_8009AA90.y = y0;
    D_8009AA90.w = W(282);
    D_8009AA90.h = 2;
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0);
    for (i = 0; i < arg0->count; i++) {
        dst.y = y0 + i * H(36) + D_80049A00->h / 24 - D_8009ADFC->r.h / 2;
        if (arg0->sel == i) {
            col = &D_80091974;
            gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->r, &dst, col, 0, 0);
        } else {
            col = (arg0->it[i].flags & 1) ? &D_80091978 : &D_8009197C;
            gfx_draw_picture_part(D_8009ADF8, &D_8009ADF8->r, &dst, col, 0, 0);
        }
        switch (i) {
        case 0:
            if (menu_is_solo_challenge()) {
                switch (arg0->it[0].sel) {
                case 0:
                    sprintf(D_80054B6C, D_8005B298, text_get_string(0x12B), text_get_string(0x43));
                    break;
                case 1:
                    sprintf(D_80054B6C, D_8005B298, text_get_string(0x12B), text_get_string(0x44));
                    break;
                case 2:
                    sprintf(D_80054B6C, D_8005B298, text_get_string(0x12B), text_get_string(0x45));
                    break;
                }
            } else {
                switch (arg0->it[0].sel) {
                case 0:
                    sprintf(D_80054B6C, D_8005B298, text_get_string(0x12B), text_get_string(0x11C));
                    break;
                case 1:
                    sprintf(D_80054B6C, D_8005B298, text_get_string(0x12B), text_get_string(0x43));
                    break;
                case 2:
                    sprintf(D_80054B6C, D_8005B298, text_get_string(0x12B), text_get_string(0x44));
                    break;
                case 3:
                    sprintf(D_80054B6C, D_8005B298, text_get_string(0x12B), text_get_string(0x45));
                    break;
                }
            }
            break;
        case 1:
            sprintf(D_80054B6C, D_8005B2D8, text_get_string(0x12C), arg0->it[1].sel + menu_get_challenge_min_offset() + 1);
            break;
        case 2:
            if (arg0->it[2].sel == 0) {
                sprintf(D_80054B6C, D_8005B354, text_get_string(0x31), text_get_string(0x2F));
            } else {
                sprintf(D_80054B6C, D_8005B354, text_get_string(0x31), text_get_string(arg0->it[2].sel * 2 + 0x26));
            }
            break;
        case 3:
            strcpy(D_80054B6C, text_get_string(0x67));
            break;
        case 4:
            strcpy(D_80054B6C, text_get_string(0x1B));
            break;
        }
        text_draw_string(1, D_80054B6C, W(122), D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
        c = (arg0->sel == i || arg0->sel == i + 1) ? &D_80091980 : &D_80091984;
        D_8009AA90.y = y0 + (i + 1) * H(36);
        gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0);
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
}

/* menu_draw_knockout_bracket - Draws the knockout tournament board: the pairs of the current round in their boxes, the match being played highlighted, losers marked, and winners sliding to their place in the next round. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; } G;
typedef struct { u32 a : 5, b : 5, done : 1, win : 2, hi : 19; s32 t0, t1; } Duel;
typedef struct { u32 b0 : 3, mode : 3, b6 : 6, n : 4, hi : 16; Duel fin; Duel semi[2]; Duel quart[4]; Duel first[8]; } Cup;
extern G *D_80049A00;
extern s8 D_80054B6C[];
extern s8 D_8005B984[];
extern s32 D_800D725C;
extern Col D_800D7270;
extern Col D_800D7274;
extern Col D_800D7284;
extern u8 D_800E18F8;
extern u8 D_800E18F9;
extern u8 D_800E18FA;
extern s32 D_800E18FC;
s8 *car_get_model_name(u8);
s32 text_get_line_height(u8);
s32 race_get_player_car(u8);
Cup *race_get_knockout_bracket(void);
s8 *text_to_lowercase(s8 *);
void sprintf();
s8 *text_get_string(s32);
u8 menu_is_slide_running(u8 *);
void text_draw_string(s32, s8 *, s16, s16, Col *, s32);
void hud_draw_moving_knockout_entry(s32, s32, s32, s32, s32, Duel *);
void hud_draw_knockout_entry(s32, Duel *, Rect *, Col *, Col *, u8, u8, Col *, u8);

#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)

static inline void type(s8 *s, s32 x, s32 t, s32 y, Col *c1, s32 al) {

    s32 len, n, j;
    Col c;

    len = strlen(s);
    n = math_mul_fixed(len << 16, t) >> 16;
    for (j = 0; j < n; j++) {
        if (s[j] == ' ' && n < len)
            n++;
        D_80054B6C[j] = s[j];
    }
    D_80054B6C[n] = 0;
    text_draw_string(0, D_80054B6C, x, y, c1, al);
    if (n < len) {
        x += text_measure_width(0, D_80054B6C);
        D_80054B6C[0] = s[n];
        D_80054B6C[1] = 0;
        c = *c1;
        text_draw_string(0, D_80054B6C, x, y, &c, al);
    }
}

#define box(k, d, px, py, c1, c2, f, hl, c3, z) { \
    s32 z_ = z; u8 f_ = f; u8 h_ = hl; \
    r.x = px; \
    r.y = py; \
    r.w = W(86); \
    r.h = H(38); \
    hud_draw_knockout_entry(k, d, &r, c1, c2, f_, h_, c3, z_); }

void menu_draw_knockout_bracket(void) {
    Rect r;
    
    Cup *cup;
    s32 x0, y0, x1, y1;
    s32 mode, n;
    u8 cur, fast, a, b, hl;
    Col *ca, *cb, *cc, *c1, *c2;
    u8 mv;
    Duel *d;
    s32 i, x, y;

    sprintf(D_80054B6C, car_get_model_name(race_get_player_car(0)));
    text_to_lowercase(D_80054B6C);
    fast = 0;
    text_draw_string(0, D_80054B6C, W(30), H(57) + text_get_line_height(0) + H(5), &D_800D7270, 0x11);
    cup = race_get_knockout_bracket();
    mode = cup->mode;
    mv = menu_is_slide_running(&D_800E18F9);
    if (menu_is_slide_running(&D_800E18FA) || (!menu_is_slide_running(&D_800E18F9) && D_800D725C == 6))
        fast = 1;
    switch (mode) {
    case 1:
        n = 8;
        d = cup->first;
        x0 = W(86);
        y0 = H(142);
        break;
    case 2:
        n = 4;
        d = cup->quart;
        x0 = W(147);
        y0 = H(142);
        break;
    case 3:
        n = 2;
        d = cup->semi;
        x0 = W(147);
        y0 = H(207);
        break;
    case 4:
        n = 1;
        d = &cup->fin;
        x0 = W(277);
        y0 = H(207);
        break;
    }
    for (i = 0; i < n; i++) {
        y = 0;
        x = 0;
        hl = 0;
        a = 0;
        b = 0;
        cur = 0;
        if (mv) {
            switch (mode) {
            case 1:
                x1 = W(147);
                y1 = H(142);
                break;
            case 2:
                x1 = W(147);
                y1 = H(207);
                break;
            case 3:
                x1 = W(277);
                y1 = H(207);
                break;
            }
        }
        switch (mode) {
        case 1:
            if (i == 4 || i == 5 || i == 6 || i == 7)
                y += H(130);
            if (i == 2 || i == 3 || i == 6 || i == 7)
                x += W(264);
            if (mv) {
                if (i / 2 == 2 || i / 2 == 3)
                    y1 += H(130);
                if (i / 2 == 1 || i / 2 == 3)
                    x1 += W(264);
            }
            break;
        case 2:
            if (i == 2 || i == 3)
                y += H(130);
            if (i == 1 || i == 3)
                x += W(264);
            if (mv) {
                if (i / 2 == 1)
                    x1 += W(264);
            }
            break;
        case 3:
            if (i == 1)
                x += W(264);
            break;
        }
        y += y0;
        if (mode != 1 || !(i & 1))
            x += x0;
        else
            x += x0 + W(120);
        if (D_800D725C == 3 && i == cup->n - 1)
            hl = 1;
        if (d[i].b == 31)
            a = 1;
        if (d[i].a == 31)
            b = 1;
        if (((D_800D725C == 2 || D_800D725C == 4 || D_800D725C == 5) && i == cup->n) || (D_800D725C == 3 && i == cup->n - 1)) {
            cur = 1;
            ca = 0;
            cb = 0;
            c2 = cc = c1 = &D_800D7270;
        } else if (d[i].done) {
            if (d[i].win == 1) {
                a = 1;
                ca = &D_800D7284;
                cb = 0;
            } else {
                b = 1;
                ca = 0;
                cb = &D_800D7284;
            }
            c2 = cc = c1 = &D_800D7274;
        } else {
            c2 = cc = c1 = &D_800D7274;
            ca = 0;
            cb = 0;
        }
        if (!mv) {
            if (menu_is_slide_running(&D_800E18F8) || fast) {
                sprintf(D_80054B6C, text_get_string(0x4F), i + 1);
                type(D_80054B6C, x + W(1), D_800E18FC, y - H(5), c2, 0x11);
            } else {
                sprintf(D_80054B6C, text_get_string(0x4F), i + 1);
                text_draw_string(0, D_80054B6C, x + W(1), y - H(5), c2, 0x11);
            }
        }
        if (!mv) {
            box(0, &d[i], x, y, ca, cc, b, hl, c2, fast ? b : 0);
        } else if (a) {
            if (i % 2 == 1)
                y1 += H(45);
            hud_draw_moving_knockout_entry(x, y, x1, y1, 0, &d[i]);
        }
        if (cur)
            text_draw_string(0, D_8005B984, x - W(2), y + H(47), &D_800D7270, 0x14);
        if (!mv) {
            box(1, &d[i], x, y + H(45), cb, c1, a, hl, c2, fast ? a : 0);
        } else if (b) {
            if (i % 2 == 1)
                y1 += H(45);
            hud_draw_moving_knockout_entry(x, y + H(45), x1, y1, 1, &d[i]);
        }
        D_800D7270.a = 0xFF;
    }
}

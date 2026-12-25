/* menu_draw_profile_card_grid - Draws the screen for loading a player profile: two memory cards side by side, each a grid of up to 15 names, with the ones already in use marked, a message for a missing or empty card, and a box with the details. */
#define OROR ||
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { s16 id; s16 x2; s16 type; u8 x6; u8 val; u8 pad8[12]; } Item;
typedef struct { u8 *title; s16 id; s8 n; s8 cur; s32 x8; u8 padC[8]; Item item[1]; } Menu;
typedef struct { u8 name[4]; u32 year:8, month:4, x12:4, day:5, x21:11; } Rec;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B1C0[];
extern u8 D_8005B1C4[];
extern u8 D_8005B1C8[];
extern u8 D_8005B1D4[];
extern u8 D_8005B1EC[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009197C[];
extern u8 D_80091984[];
extern u8 D_8009198C[];
extern Rect D_8009AA90;
extern u8 D_8009AAE0;
extern u8 D_8009AB08[];
extern u8 D_8009AB8C[];
extern u8 D_8009ABF0[];
extern s32 D_8009ACF0;
extern u8 D_8009ACF8[];
extern u8 D_8009AE00[];
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 text_get_text_height(s32, u8 *);
s32 text_get_line_height(s32);
void text_swap_button_names(u8 *, s32);
u8 race_get_game_mode(void);
void sprintf();
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
s32 save_get_card_profile_count(s32);
s32 save_get_card_free_blocks(s32);
Rec *save_get_card_profile_entry(s32, s32);
u8 save_is_card_profile_in_use(s32, s32);
s32 save_get_card_state(s32);
void menu_draw_box_outline(Rect *, u8 *);
void menu_draw_option_list(Menu *, s32, s32, s32, s32, s32);
s32 menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void menu_draw_profile_info_box(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
void *menu_get_main_page(void);
s32 menu_get_active_pad(void);

#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define COLX (W(192) + (D_80049A00->w - W(192) * 2) * row)

static inline void crumbs(s32 x, s32 y, u8 **s, s32 n) {
    s32 i;
    u8 hi;
    u8 *col;

    for (i = 0; i < n; i++) {
        hi = i == n - 1;
        col = hi ? D_80091974 : D_80091978;
        strcpy(D_8009ACF8, s[i]);
        x = menu_draw_path_step(x, y, col, hi, D_8009ACF8);
    }
}

void menu_draw_profile_card_grid(Menu *arg0) {
    Rect r;
    u8 *strs[4];
    s32 cols = 5;
    s32 w, page, x, y, xa, ya, xb, yb, i, j, k, row, idx, cnt, first, last, n, gap, h;
    u8 *col, *c1;
    u8 **s;
    Rec *rec;
    u8 hi;

    page = arg0->item[arg0->cur].val / cols;
    w = text_measure_width(1, D_8005B1C0) + 2;
    menu_draw_elapsed_time();
    if (D_8009AAE0) {
        sprintf(D_8009ABF0, text_get_string(11));
        strs[0] = D_8009ABF0;
        xa = W(24);
        ya = H(46) + 6;
        s = strs;
        n = 1;
        if (arg0->x8 != 0 && arg0 != menu_get_main_page()) {
            xa = menu_draw_heading_trail(arg0->x8, xa, ya, 0, n, s, n);
        }
        c1 = D_80091974;
        if (arg0->title != 0) {
            strcpy(D_80054B6C, arg0->title);
        } else {
            strcpy(D_80054B6C, text_get_string(arg0->id));
        }
        menu_draw_path_step(xa, ya, c1, 1, D_80054B6C);
    } else {
        switch (race_get_game_mode()) {
        case 0:
            strs[0] = text_get_string(0xD0);
            strs[1] = text_get_string(0xC);
            break;
        case 1:
            strs[0] = text_get_string(0xD0);
            strs[1] = text_get_string(0xD);
            break;
        case 2:
            strs[0] = text_get_string(0xD0);
            strs[1] = text_get_string(0xF);
            break;
        case 3:
            strs[0] = text_get_string(0xD0);
            strs[1] = text_get_string(0x10);
            break;
        case 4:
            strs[0] = text_get_string(0xD0);
            strs[1] = text_get_string(0xE);
            break;
        case 5:
            strs[0] = text_get_string(0x94);
            strs[1] = text_get_string(0xC);
            break;
        case 6:
            strs[0] = text_get_string(0x94);
            strs[1] = text_get_string(0xCB);
            break;
        case 7:
            strs[0] = text_get_string(0x94);
            strs[1] = text_get_string(0x10);
            break;
        }
        sprintf(D_8009ABF0, text_get_string(0xC5), D_8009ACF0);
        strs[2] = D_8009ABF0;
        strs[3] = text_get_string(0x163);
        yb = H(46) + 6;
        crumbs(W(24), yb, strs, 4);
    }
    for (row = 0; row < 2; row++) {
        first = row * cols;
        last = (row + 1) * cols - 1;
        cnt = save_get_card_profile_count(row);
        save_get_card_free_blocks(row);
        if (save_get_card_state(row) == 3) {
            sprintf(D_80054B6C, text_get_string(0xED), row + 1);
            if (arg0->cur < 3 && arg0->item[arg0->cur].val >= first && arg0->item[arg0->cur].val <= last) {
                col = D_80091974;
            } else {
                col = D_80091978;
            }
        } else {
            sprintf(D_80054B6C, text_get_string(0xED), row + 1);
            col = D_8009197C;
        }
        text_draw_string(1, D_80054B6C, COLX, H(208) + H(10), col, 0x22);
        D_8009AA90.x = COLX - w * (cols / 2);
        D_8009AA90.x = D_8009AA90.x - W(4) * (cols / 2) - w / 2;
        D_8009AA90.y = H(208) + text_get_line_height(1) + H(2) * 2;
        gap = W(4) + 1;
        D_8009AA90.w = cols * (w + gap);
        h = (H(26) + H(2) * 2) * 3;
        D_8009AA90.x -= 8;
        D_8009AA90.y -= 10;
        D_8009AA90.w += 8;
        D_8009AA90.h = h;
        menu_draw_box_outline(&D_8009AA90, col);
        for (k = 0; k < 3; k++) {
if (k) n = 0;
            for (j = 0; j < cols; j++) {
                x = COLX;
                x -= w * 2;
                x -= W(4) * 2;
                x += j * w;
                x += j * W(4);
                y = H(208) + k * H(26) + text_get_line_height(1) + H(2) * 2;
                D_8009AA90.w = w;
                D_8009AA90.x = x - w / 2;
                D_8009AA90.y = y - H(2);
                D_8009AA90.h = text_get_line_height(1) + H(2) * 2;
                idx = j + k * cols;
                r.x = D_8009AA90.x - 1;
                r.y = D_8009AA90.y - 1;
                r.w = D_8009AA90.w + 2;
                r.h = D_8009AA90.h + 2;
                if (save_get_card_state(row) == 3 && idx < cnt) {
                    rec = save_get_card_profile_entry(row, idx);
                    sprintf(D_80054B6C, D_8005B1C4, rec);
                    if (save_is_card_profile_in_use(row, idx)) {
                        if (row == page && arg0->item[k].val % cols == idx % cols && arg0->cur == k) {
                            menu_draw_box_outline(&r, D_80091974);
                            gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_8009198C, 1);
                            text_draw_string(1, D_80054B6C, x, y, D_80091984, 10);
                        } else {
                            gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_8009198C, 1);
                            text_draw_string(1, D_80054B6C, x, y, D_80091984, 10);
                        }
                    } else {
                        if (row == page && arg0->item[k].val % cols == idx % cols && arg0->cur == k) {
                            menu_draw_box_outline(&r, D_80091974);
                            gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_8009198C, 1);
                            text_draw_string(1, D_80054B6C, x, y, D_80091974, 10);
                        } else {
                            gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_8009197C, 1);
                            text_draw_string(1, D_80054B6C, x, y, D_80091978, 10);
                        }
                    }
                }
            }
        }

        if ((u32)save_get_card_state(row) < 3) {
            sprintf(D_80054B6C, text_get_string(0xF1), row + 1);
            text_draw_string(1, D_80054B6C, COLX, H(208) - text_get_text_height(1, D_80054B6C) / 2 + H(26) * 3 / 2 + text_get_line_height(1) + H(2) * 2 + 8, D_80091974, 0x12);
        } else if (save_get_card_profile_count(row) == 0) {
            sprintf(D_80054B6C, text_get_string(0x16A), row + 1);
            text_draw_string(1, D_80054B6C, COLX, H(208) - text_get_text_height(1, D_80054B6C) / 2 + H(26) * 3 / 2 + text_get_line_height(1) + H(2) * 2 + 8, D_80091974, 0x12);
        }
    }
    menu_draw_option_list(arg0, 0, H(388), -1, 3, 1);
    if (arg0->cur < 3) {
        row = arg0->item[arg0->cur].val / cols;
        j = arg0->item[arg0->cur].val % cols;
        idx = j + arg0->cur * cols;
        cnt = save_get_card_profile_count(row);
        save_get_card_free_blocks(row);
        if (idx < cnt) {
            rec = save_get_card_profile_entry(row, idx);
            sprintf(D_8009AE00, D_8005B1C8, text_get_string(0x122), text_get_string(0x7E), text_get_string(0x80));
            sprintf(D_8009AB08, D_8005B1D4, text_get_string(0x123), rec, rec->day, rec->month, rec->year + 0x73A);
            if (save_is_card_profile_in_use(row, idx)) {
                strcpy(D_8009AB8C, text_get_string(0xC8));
            } else {
                sprintf(D_8009AB8C, text_get_string(0x124));
                text_swap_button_names(D_8009AB8C, menu_get_active_pad());
            }
        } else {
            D_8009AE00[0] = D_8005B1EC[0];
            D_8009AB08[0] = D_8005B1EC[0];
            D_8009AB8C[0] = D_8005B1EC[0];
        }
    } else {
        D_8009AE00[0] = D_8005B1EC[0];
        D_8009AB08[0] = D_8005B1EC[0];
        D_8009AB8C[0] = D_8005B1EC[0];
    }
    menu_draw_profile_info_box();
    menu_draw_help_line(text_get_string(0xE2), 1);
}

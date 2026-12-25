/* menu_draw_rally_gearbox_choice - Draws the gearbox screen of the rally modes and the challenge: whose turn it is and one line with manual and automatic side by side, the chosen one lit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
typedef struct { u8 *title; s16 id; s8 n; u8 pad7; s32 x8; u8 padC[8]; s16 x14; u8 pad16[4]; u8 x1A; u8 x1B; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_80091980[];
extern Rect D_8009AA90;
extern u8 D_8009ABF0[];
extern Spr *D_8009ADFC;
s32 race_get_player_count(void);
s32 race_get_game_mode(void);
u8 *race_get_player_driver_name(s32);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 text_measure_width(s32, u8 *);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void sprintf(u8 *, u8 *, s32);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
void menu_draw_option_strip(void *, s32);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
s32 menu_get_players_left(void);
void *menu_get_car_strip(void);
void *menu_get_main_page(void);

void menu_draw_rally_gearbox_choice(Menu *arg0) {
    u8 *strs[2];
    u8 buf[8];
    Rect r = {D_80049A00->w * 100 / 640, 0, D_8009ADFC->r.w, D_8009ADFC->r.h};
    s32 x, y, x2, y2, i, id, k, n0, w;
    u8 *col;
    u8 *c1;
    u8 *p;
    u8 **s;
    s32 n;


    menu_draw_elapsed_time();
    p = text_get_string(0xC5);
    sprintf(D_8009ABF0, p, (race_get_player_count() & 0xFF) - (menu_get_players_left() & 0xFF));
    n = 2;
    k = race_get_player_count();
    n0 = menu_get_players_left();
    k--;
    k -= n0;
    strcpy(buf, race_get_player_driver_name((u8)k));
    strs[0] = D_8009ABF0;
    strs[1] = buf;
    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    s = strs;
    if (arg0->x8 != 0 && arg0 != menu_get_main_page()) {
        x = menu_draw_heading_trail(arg0->x8, x, y, 0, n, s, n);
    }
    c1 = D_80091974;
    if (arg0->title != 0) {
        strcpy(D_80054B6C, arg0->title);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(x, y, c1, 1, D_80054B6C);
    y2 = (D_80049A00->h * 56 / 480 + D_80049A00->h * 374 / 480) / 2 - arg0->n * (D_80049A00->h * 36 / 480) / 2;
    D_8009AA90.x = D_80049A00->w * 99 / 640;
    D_8009AA90.y = y2;
    D_8009AA90.w = D_80049A00->w * 282 / 640;
    D_8009AA90.h = 2;
    col = D_80091974;
    gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_80091980, 0);
    r.y = y2 + D_80049A00->h / 24 - D_8009ADFC->r.h / 2;
    gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->r, &r, col, 0, 0);
    strcpy(D_80054B6C, text_get_string(arg0->x14));
    x2 = D_80049A00->w * 122 / 640;
    text_draw_string(1, D_80054B6C, x2, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
    for (i = 0; i < arg0->x1A; i++) {
        if (arg0->x1B == i) {
            col = D_80091974;
        } else {
            col = D_80091978;
        }
        w = text_measure_width(1, D_80054B6C);
        x2 += D_80049A00->w / 64 + w;
        id = i + 0x11A;
        text_draw_string(1, text_get_string(id), x2, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
        strcpy(D_80054B6C, text_get_string(id));
    }
    D_8009AA90.y = y2 + D_80049A00->h * 36 / 480;
    gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_80091980, 0);
    if ((race_get_game_mode() & 0xFF) != 4) {
        menu_draw_option_strip(menu_get_car_strip(), 0);
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
}

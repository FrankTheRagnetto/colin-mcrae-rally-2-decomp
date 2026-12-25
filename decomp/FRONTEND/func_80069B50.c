/* menu_draw_trophy_screen - Draws the first player's trophy page: championship, each of the eight rallies and the arcade races, for the three difficulty levels. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 *text; s16 id; s8 n; s8 cur; } Menu;
extern Scr *D_80049A00;
extern const Rect D_8005B154;
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009197C[];
extern Rect D_8009AA90;
extern void *D_8009AAE8[];
extern u8 D_8009ACF8[];
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 *race_get_player_driver_name(s32);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(void *, Rect *, Rect *, u8 *, s32, s32);
s32 save_get_best_rally_result(s32, s32, s32);
s32 save_get_championship_trophy(s32, s32);
s32 save_get_arcade_trophy(s32, s32, s32);
void menu_draw_box_outline(Rect *, u8 *);
s32 menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_trophy_cell(s32, s32, s32);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

static inline void crumbs(u8 **names, s32 n) {
    s32 i, x, y;
    u8 *col;
    u8 on;

    y = Y(46) + 6;
    x = X(24);
    for (i = 0; i < n; i++) {
        on = i == n - 1;
        col = on ? D_80091974 : D_80091978;
        strcpy(D_8009ACF8, names[i]);
        x = menu_draw_path_step(x, y, col, on, D_8009ACF8);
    }
}

void menu_draw_trophy_screen(Menu *arg0) {
    Rect r = D_8005B154;
    u8 *names[4];
    s32 i, j, x, y, v;
    u8 *col;
    u8 on;

    names[0] = text_get_string(0xB);
    names[1] = text_get_string(0x59);
    names[2] = race_get_player_driver_name(0);
    names[3] = text_get_string(arg0->id);
    crumbs(names, 4);
    menu_draw_elapsed_time();
    text_draw_string(1, text_get_string(0xC), X(320), Y(70), D_80091974, 0x12);
    for (i = 0; i < 3; i++) {
        { menu_draw_trophy_cell((i + 1) * X(160), Y(70) + Y(25), save_get_championship_trophy(0, i)); }
        text_draw_string(1, text_get_string(i + 0xB9), (i + 1) * X(160), Y(70) + Y(25) - Y(4), D_80091978, 0x22);
    }
    text_draw_string(1, text_get_string(0xD), X(320), Y(160), D_80091974, 0x12);
    for (i = 0; i < 3; i++) {
        text_draw_string(1, text_get_string(i + 0xB9), X(180) - X(32), Y(10) + Y(160) + Y(24) + Y(30) * i, D_80091978, 0xC);
    }
    for (j = 0; j < 8; j++) {
        D_8009AA90.x = X(180) + j * X(50) - 9;
        D_8009AA90.y = Y(10) + Y(160);
        D_8009AA90.w = r.w;
        D_8009AA90.h = r.h;
        gfx_draw_picture_part(D_8009AAE8[j], &r, &D_8009AA90, D_80091974, 0, 0);
        for (i = 0; i < 3; i++) {
            { v = save_get_best_rally_result(0, j, i); menu_draw_trophy_cell(X(180) + j * X(50), Y(10) + Y(160) + Y(24) + Y(30) * i, v); }
        }
    }
    text_draw_string(1, text_get_string(0xBF), X(320), Y(325), D_80091974, 0x12);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            text_draw_string(1, text_get_string(0xD2), X(300), Y(5) + Y(325) + Y(24) - Y(4), D_80091978, 0x22);
            text_draw_string(1, text_get_string(0xD1), X(380), Y(5) + Y(325) + Y(24) - Y(4), D_80091978, 0x22);
        }
        text_draw_string(1, text_get_string(i + 0xB9), X(300) - X(32), Y(5) + Y(325) + Y(24) + Y(30) * i, D_80091978, 0xC);
        { v = save_get_arcade_trophy(0, 0, i); menu_draw_trophy_cell(X(300), Y(5) + Y(325) + Y(24) + Y(30) * i, v); }
        if (i != 0) {
            { v = save_get_arcade_trophy(0, 1, i); menu_draw_trophy_cell(X(380), Y(5) + Y(325) + Y(24) + Y(30) * i, v); }
        } else {
            D_8009AA90.x = X(380) - X(48) / 2;
            D_8009AA90.y = Y(5) + Y(325) + Y(24) + Y(30) * i;
            D_8009AA90.w = X(48);
            D_8009AA90.h = Y(28);
            gfx_draw_color_box(D_80049A00->list, &D_8009AA90, D_8009197C, 1);
            menu_draw_box_outline(&D_8009AA90, D_80091978);
        }
    }
}

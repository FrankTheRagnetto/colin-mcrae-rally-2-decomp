/* menu_draw_player_count_screen - Draws the screen that asks how many players will take part: heading for the chosen game mode, row of choices and one shimmering figure per player. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 p; s16 w, h; } G;
typedef struct { u8 *str; s16 id; s8 u6, last; s32 alt; } M;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
extern s16 D_800987F4;
s32 sys_get_clock_hundredths(void);
s32 race_get_game_mode(void);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
M *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void *menu_get_player_count_strip(void);
void menu_draw_option_strip(void *, s32);
void menu_draw_player_figure(s32, s32, s32);
void menu_draw_help_line(u8 *, s32);

void menu_draw_player_count_screen(M *arg0) {
    u8 *lab[2];
    s32 x, y, i, cell, n;
    u8 *col;
    u8 **p;

    D_800987F4 = (u32)(~sys_get_clock_hundredths() << 13) / 360;
    switch ((u8)race_get_game_mode()) {
    case 0:
        lab[0] = text_get_string(0xD0);
        lab[1] = text_get_string(0xC);
        break;
    case 1:
        lab[0] = text_get_string(0xD0);
        lab[1] = text_get_string(0xD);
        break;
    case 2:
        lab[0] = text_get_string(0xD0);
        lab[1] = text_get_string(0xF);
        break;
    case 3:
        lab[0] = text_get_string(0xD0);
        lab[1] = text_get_string(0x10);
        break;
    case 4:
        lab[0] = text_get_string(0xD0);
        lab[1] = text_get_string(0x11);
        break;
    case 5:
        lab[0] = text_get_string(0x94);
        lab[1] = text_get_string(0xC);
        break;
    case 6:
        lab[0] = text_get_string(0x94);
        lab[1] = text_get_string(0xCB);
        break;
    case 7:
        lab[0] = text_get_string(0x94);
        lab[1] = text_get_string(0x10);
        break;
    }
    menu_draw_elapsed_time();
    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    n = 2;
    p = lab;
    if (arg0->alt != 0 && arg0 != menu_get_main_page()) {
        x = menu_draw_heading_trail(arg0->alt, x, y, 0, n, p, n);
    }
    col = D_80091974;
    if (arg0->str) {
        strcpy(D_80054B6C, arg0->str);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
    menu_draw_option_strip(menu_get_player_count_strip(), 1);
    { s32 a = D_80049A00->w * 8 / 640; s32 g = a - D_80049A00->w * 6 / 640; cell = a * 7; cell -= g; }
    y = D_80049A00->h / 2 - D_80049A00->h * 8 / 480 * 15 / 2 + (D_80049A00->h * 8 / 480 - D_80049A00->h * 6 / 480) / 2;
    { s32 tot = D_80049A00->w * 10 / 640 * arg0->last + (arg0->last + 1) * cell; x = D_80049A00->w / 2 - tot / 2; }
    for (i = 0; i < arg0->last + 1; i++) {
        menu_draw_player_figure(x, y, D_800987F4);
        x += D_80049A00->w * 8 / 640 * 7 - (D_80049A00->w * 8 / 640 - D_80049A00->w * 6 / 640);
        x += D_80049A00->w * 10 / 640;
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
}

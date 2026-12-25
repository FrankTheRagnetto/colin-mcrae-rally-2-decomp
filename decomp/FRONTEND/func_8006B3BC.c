/* menu_draw_difficulty_choice - Draws the difficulty screen: play time in the corner, a heading naming the kind of game being set up, the list of three levels, and the scrolling main menu strip at the bottom. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 p[4]; s16 x, y; } Scr;
typedef struct { u8 *text; s16 id; s16 x6; s32 x8; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
u8 race_get_game_mode(void);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void menu_draw_option_list(Menu *, s32, s32, s32, s32, s32);
s32 menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_main_strip(Menu *, s32, s32);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
Menu *menu_get_main_page(void);

static inline void title(Menu *m, u8 **s, s32 n) {
    s32 x, y;
    u8 *col;

    x = D_80049A00->x * 24 / 640;
    y = D_80049A00->y * 46 / 480 + 6;
    if (m->x8 != 0 && m != menu_get_main_page()) {
        x = menu_draw_heading_trail(m->x8, x, y, 0, n, s, n);
    }
    col = D_80091974;
    if (m->text != 0) {
        strcpy(D_80054B6C, m->text);
    } else {
        strcpy(D_80054B6C, text_get_string(m->id));
    }
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
}

void menu_draw_difficulty_choice(Menu *m) {
    u8 *s[2];

    menu_draw_elapsed_time();
    switch (race_get_game_mode()) {
    case 0:
        s[0] = text_get_string(0xD0);
        s[1] = text_get_string(0xC);
        break;
    case 1:
        s[0] = text_get_string(0xD0);
        s[1] = text_get_string(0xD);
        break;
    case 2:
        s[0] = text_get_string(0xD0);
        s[1] = text_get_string(0xF);
        break;
    case 3:
        s[0] = text_get_string(0xD0);
        s[1] = text_get_string(0x10);
        break;
    case 4:
        s[0] = text_get_string(0xD0);
        s[1] = text_get_string(0x11);
        break;
    case 5:
        s[0] = text_get_string(0x94);
        s[1] = text_get_string(0xC);
        break;
    case 6:
        s[0] = text_get_string(0x94);
        s[1] = text_get_string(0xCB);
        break;
    case 7:
        s[0] = text_get_string(0x94);
        s[1] = text_get_string(0x10);
        break;
    }
    title(m, s, 2);
    menu_draw_option_list(m, 0, -1, -1, 0, 1);
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}

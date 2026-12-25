/* menu_draw_driver_select - Draws the page where each player in turn chooses who they are: the game mode and player number on top, then the saved drivers' names, a new driver and the load line. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 p[4]; s16 x, y; } Scr;
typedef struct { s32 x0; s16 id; } Arg;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern s32 D_8009ACF0;
extern u8 D_8009ACF8[];
u8 race_get_game_mode(void);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void menu_draw_option_list(Arg *, s32, s32, s32, s32, s32);

void menu_draw_driver_select(Arg *arg0) {
    u8 *s[4];
    s32 x, y, i;
    u8 last;
    u8 *col;
    u8 **p;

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
        s[1] = text_get_string(0xE);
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
    menu_draw_elapsed_time();
    sprintf(D_80054B6C, text_get_string(0xC5), D_8009ACF0);
    s[2] = D_80054B6C;
    s[3] = text_get_string(arg0->id);
    p = s;
    y = D_80049A00->y * 46 / 480 + 6;
    x = D_80049A00->x * 24 / 640;
    for (i = 0; i < 4; i++) {
        last = i == 3;
        col = last ? D_80091974 : D_80091978;
        strcpy(D_8009ACF8, p[i]);
        x = menu_draw_path_step(x, y, col, last, D_8009ACF8);
    }
    menu_draw_option_list(arg0, 0, -1, -1, 0, 1);
    menu_draw_help_line(text_get_string(0xE2), 1);
}

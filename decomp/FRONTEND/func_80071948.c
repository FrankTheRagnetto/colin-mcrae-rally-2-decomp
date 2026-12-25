/* menu_draw_weather_select - Draws the page that asks for the weather of the single stage just chosen: a list with a leave-it-to-the-game line and the kinds of weather that rally can have. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 *str; s16 id; s32 cb; } Item;
typedef struct { u16 a, b; s16 w, h; } Mode;
extern Mode *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
u8 race_get_game_mode(void);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
Item *menu_get_weather_page(void);
Item *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_option_list(Item *, s32, s32, s32, s32, s32);
static inline void head(Item *arg0, s32 n, u8 **names, s32 cnt) {
    s32 x, y;
    u8 *col;
    menu_draw_elapsed_time();
    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    if (arg0->cb != 0 && arg0 != menu_get_main_page()) {
        x = menu_draw_heading_trail(arg0->cb, x, y, 0, n, names, cnt);
    }
    col = D_80091974; cnt = 0;
    if (arg0->str != NULL) strcpy(D_80054B6C, arg0->str);
    else strcpy(D_80054B6C, text_get_string(arg0->id));
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
}
void menu_draw_weather_select(Item *arg0) {
    u8 *names[2];
    switch (race_get_game_mode()) {
    case 1:
        names[0] = text_get_string(0xD0);
        names[1] = text_get_string(0xD);
        break;
    case 2:
        names[0] = text_get_string(0xD0);
        names[1] = text_get_string(0xF);
        break;
    case 3:
        names[0] = text_get_string(0xD0);
        names[1] = text_get_string(0x10);
        break;
    }
    head(arg0, 2, names, 2);
    menu_draw_option_list(menu_get_weather_page(), 0, -1, -1, 0, 1);
    menu_draw_help_line(text_get_string(0xE2), 1);
}

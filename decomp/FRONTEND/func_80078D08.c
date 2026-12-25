/* menu_draw_records_list - Draws the page listing the five kinds of best-times table; opened from a driver's profile it also puts that driver's name in the page path. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 p[4]; s16 x, y; } Scr;
typedef struct { u8 *text; s16 id; s32 sub; } Arg;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009AAE0;
extern u8 D_8009ACF8[];
u8 *race_get_player_driver_name(s32);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, s32, s32);
void menu_draw_elapsed_time(void);
void menu_draw_option_list(Arg *, s32, s32, s32, s32, s32);
Arg *menu_get_main_page(void);

void menu_draw_records_list(Arg *arg0) {
    if (D_8009AAE0 != 0) {
        u8 *s[4];
        s32 x, y, i;
        u8 last;
        u8 *col;
        u8 **p;

        s[0] = text_get_string(0xB);
        s[1] = text_get_string(0x59);
        s[2] = race_get_player_driver_name(0);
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
    } else {
        s32 x, y;
        u8 *col;

        x = D_80049A00->x * 24 / 640;
        y = D_80049A00->y * 46 / 480 + 6;
        if (arg0->sub != 0 && arg0 != menu_get_main_page()) {
            x = menu_draw_heading_trail(arg0->sub, x, y, 0, 1, 0, -1);
        }
        col = D_80091974;
        if (arg0->text) {
            strcpy(D_80054B6C, arg0->text);
        } else {
            strcpy(D_80054B6C, text_get_string(arg0->id));
        }
        menu_draw_path_step(x, y, col, 1, D_80054B6C);
    }
    menu_draw_elapsed_time();
    menu_draw_option_list(arg0, 0, -1, -1, 0, 1);
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}

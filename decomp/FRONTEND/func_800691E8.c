/* menu_draw_driver_screen - Draws the page of the first player's driver profile: heading, the driver's name as a title and the list of what can be opened, with the main menu dimmed below. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 f0; s16 name; } Menu;
extern Rect *D_80049A00;
extern Col D_80091974;
extern Col D_80091978;
extern u8 D_8009ACF8[];
u8 *race_get_player_driver_name(s32);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
s32 menu_draw_path_step(s32, s32, Col *, s32, u8 *);
void menu_draw_option_list(Menu *, u8 *, s32, s32, s32, s32);
void menu_draw_main_strip(void *, s32, s32);
void *menu_get_main_page(void);

void menu_draw_driver_screen(Menu *arg0) {
    u8 *names[3];
    s32 x, y, i;
    u8 sel;
    Col *col;
    u8 **p;

    menu_draw_elapsed_time();
    names[0] = text_get_string(0xB);
    names[1] = text_get_string(arg0->name);
    names[2] = race_get_player_driver_name(0);
    p = names;
    y = D_80049A00->h * 46 / 480 + 6;
    x = D_80049A00->w * 24 / 640;
    for (i = 0; i < 3; i++) {
        sel = i == 2;
        col = sel ? &D_80091974 : &D_80091978;
        strcpy(D_8009ACF8, p[i]);
        x = menu_draw_path_step(x, y, col, sel, D_8009ACF8);
    }
    menu_draw_option_list(arg0, race_get_player_driver_name(0), -1, -1, 0, 1);
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}

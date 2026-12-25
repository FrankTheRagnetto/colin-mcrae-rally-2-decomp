/* menu_draw_settings_file_screen - Draws the page for loading or saving the game settings: heading, the two choices as a list and the dimmed main menu below. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; s16 w, h; } Scr;
typedef struct { u8 *text; s16 id; s16 unk6; void *list; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
Menu *menu_get_main_page(void);
s32 menu_draw_heading_trail();
void menu_draw_path_step();
void menu_draw_option_list();
void menu_draw_main_strip();

void menu_draw_settings_file_screen(Menu *arg0) {
    s32 x, y;
    u8 *col;

    menu_draw_elapsed_time();
    x = (D_80049A00->w * 24) / 640;
    y = (D_80049A00->h * 46) / 480 + 6;
    if (arg0->list != 0 && arg0 != menu_get_main_page())
        x = menu_draw_heading_trail(arg0->list, x, y, 0, 1, 0, -1);
    col = D_80091974;
    if (arg0->text)
        strcpy(D_80054B6C, arg0->text);
    else
        strcpy(D_80054B6C, text_get_string(arg0->id));
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
    menu_draw_option_list(arg0, 0, -1, -1, 0, 1);
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}

/* menu_draw_arcade_game_types - Draws the page where the kind of arcade game is chosen, one of three: page path, play time and the list of choices. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 *text; s16 id; s16 p6; s32 icon; } Item;
typedef struct { s32 p; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
Item *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_option_list(Item *, s32, s32, s32, s32, s32);
void menu_draw_main_strip(Item *, s32, s32);

static inline void title(Item *a, s32 x, s32 y, u8 *t) {
    if (a->text != 0) {
        strcpy(D_80054B6C, a->text);
    } else {
        strcpy(D_80054B6C, text_get_string(a->id));
    }
    menu_draw_path_step(x, y, t, 1, D_80054B6C);
}
static inline void icon(Item *a, s32 x, s32 y, u8 **s, s32 n, s32 m) {
    if (a->icon != 0 && a != menu_get_main_page()) {
        x = menu_draw_heading_trail(a->icon, x, y, 0, n, s, m);
    }
    title(a, x, y, D_80091974);
}

void menu_draw_arcade_game_types(Item *arg0) {
    u8 *s;
    s32 x, y;

    s = text_get_string(0x94);
    menu_draw_elapsed_time();
    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    icon(arg0, x, y, &s, 1, 1);
    menu_draw_option_list(arg0, 0, -1, -1, 0, 1);
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}

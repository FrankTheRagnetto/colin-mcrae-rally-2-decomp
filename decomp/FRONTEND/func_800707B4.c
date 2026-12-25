/* menu_draw_rally_select - Draws the page for choosing the rally: a sliding strip with the eight countries and, in the middle, the waving flag of the chosen one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 *text; s16 id; s8 n, cur; s32 icon; } Item;
typedef struct { s32 p; s16 w, h; } Scr;
typedef struct { u8 b[0xD8]; } Page;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern Page D_80091028[];
extern u8 D_80091974[];
u8 race_get_game_mode(void);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void menu_draw_waving_flag(s32, s32, Page *);
void menu_draw_option_strip(void *, s32);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void *menu_get_rally_strip(void);
Item *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);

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

void menu_draw_rally_select(Item *arg0) {
    u8 *s[2];
    s32 cw, sp;

    switch (race_get_game_mode()) {
    case 1:
        s[0] = text_get_string(0xD0);
        s[1] = text_get_string(13);
        break;
    case 2:
        s[0] = text_get_string(0xD0);
        s[1] = text_get_string(15);
        break;
    case 3:
        s[0] = text_get_string(0xD0);
        s[1] = text_get_string(16);
        break;
    }
    menu_draw_elapsed_time();
    icon(arg0, D_80049A00->w * 24 / 640, D_80049A00->h * 46 / 480 + 6, s, 2, 2);
    menu_draw_option_strip(menu_get_rally_strip(), 1);
#define CW (D_80049A00->w * 18 / 640)
#define SP (D_80049A00->w * 11 / 640)
    menu_draw_waving_flag(D_80049A00->w / 2 - CW * 9 + (CW - SP) / 2, D_80049A00->h * 100 / 480, &D_80091028[arg0->cur]);
    menu_draw_help_line(text_get_string(0xE2), 1);
}

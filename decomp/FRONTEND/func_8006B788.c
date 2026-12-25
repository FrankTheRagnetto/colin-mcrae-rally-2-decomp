/* menu_draw_turns_choice - Draws the screen where several players choose between driving at the same time and taking turns, with a heading for the kind of game and the strip of choices at the bottom. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; s16 w, h; } Scr;
typedef struct { u8 *text; s16 id; s16 unk6; void *list; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
s32 race_get_game_mode(void);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void *menu_get_player_count_strip(void);
Menu *menu_get_main_page(void);
s32 menu_draw_heading_trail();
void menu_draw_path_step();
void menu_draw_option_list();
void menu_draw_option_strip();

static inline void draw(Menu *arg0, u8 **strs, s32 n) {
    s32 x, y;
    u8 *col;

    menu_draw_elapsed_time();
    x = (D_80049A00->w * 24) / 640;
    y = (D_80049A00->h * 46) / 480 + 6;
    if (arg0->list != 0 && arg0 != menu_get_main_page())
        x = menu_draw_heading_trail(arg0->list, x, y, 0, n, strs, n);
    col = D_80091974;
    if (arg0->text)
        strcpy(D_80054B6C, arg0->text);
    else
        strcpy(D_80054B6C, text_get_string(arg0->id));
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
    menu_draw_option_list(arg0, 0, -1, -1, 0, 1);
}

void menu_draw_turns_choice(Menu *arg0) {
    u8 *strs[2];

    switch ((u8)race_get_game_mode()) {
    case 0:
        strs[0] = text_get_string(0xD0);
        strs[1] = text_get_string(0xC);
        break;
    case 1:
        strs[0] = text_get_string(0xD0);
        strs[1] = text_get_string(0xD);
        break;
    case 2:
        strs[0] = text_get_string(0xD0);
        strs[1] = text_get_string(0xF);
        break;
    case 3:
        strs[0] = text_get_string(0xD0);
        strs[1] = text_get_string(0x10);
        break;
    case 4:
        strs[0] = text_get_string(0xD0);
        strs[1] = text_get_string(0x11);
        break;
    case 5:
        strs[0] = text_get_string(0x94);
        strs[1] = text_get_string(0xC);
        break;
    case 6:
        strs[0] = text_get_string(0x94);
        strs[1] = text_get_string(0xCB);
        break;
    case 7:
        strs[0] = text_get_string(0x94);
        strs[1] = text_get_string(0x10);
        break;
    }
    draw(arg0, strs, 2);
    menu_draw_option_strip(menu_get_player_count_strip(), 0);
    menu_draw_help_line(text_get_string(0xE2), 1);
}

/* menu_draw_rally_car_choice - Draws the car choice screen for rallies and time trial: whose turn it is, three pictures of the car, the driven wheels, bars for engine strength and weight, and the scrolling strip of car names. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 unk38[1]; } Scr;
typedef struct { u8 *text; s16 id; u8 unk6; s8 unk7; void *list; } Menu;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, cd; } Col;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern const Col D_8005B130;
extern u8 D_8005B1C4[];
extern const Col D_8005B274;
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009ABF0[];
extern s32 D_8009B530[];
void text_draw_string(s32, u8 *, s16, s16, void *, s32);
s32 car_get_base_model(s32);
s32 race_get_player_count(void);
u8 *race_get_player_driver_name(u8);
void sprintf();
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void gfx_draw_color_box(void *, Rect *, void *, s32);
void gfx_draw_picture_at(s32, s32, s32, Col *, s32);
void menu_draw_option_strip();
void menu_draw_path_step();
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void menu_get_car_ratings(s32, s32 *, s32 *, s32 *);
s32 menu_draw_heading_trail();
s32 menu_get_players_left(void);
void *menu_get_car_strip(void);
Menu *menu_get_main_page(void);
s32 menu_get_car_picture_left(s32);
s32 menu_get_car_picture_middle(s32);
s32 menu_get_car_picture_right(s32);

static inline void draw(Menu *arg0, u8 **strs, s32 n) {
    s32 x, y;
    u8 *col;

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
}

static inline void bar(Rect *r, u8 *str, s32 x, s32 y, s32 n) {
    s32 i;

    r->x = x;
    r->y = y;
    r->w = 8;
    r->h = 8;
    for (i = 0; i < 11; i++) {
        if (i < n) {
            gfx_draw_color_box(D_80049A00->unk38, r, D_80091974, 0);
        } else {
            gfx_draw_color_box(D_80049A00->unk38, r, D_80091978, 0);
        }
        r->x += r->w + 2;
    }
    if (str != 0) {
        text_draw_string(1, str, r->x, y + 0x18, D_80091978, 0x14);
    }
}

void menu_draw_rally_car_choice(Menu *arg0) {
    u8 *strs[2];
    u8 name[8];
    u8 *fmt;
    s32 k, m;

    menu_draw_elapsed_time();
    fmt = text_get_string(0xC5);
    sprintf(D_8009ABF0, fmt, (u8)race_get_player_count() - (u8)menu_get_players_left());
    strcpy(name, race_get_player_driver_name(race_get_player_count() - 1 - menu_get_players_left()));
    strs[0] = D_8009ABF0;
    strs[1] = name;
    draw(arg0, strs, 2);
    menu_draw_option_strip(menu_get_car_strip(), 1);
    if (menu_get_car_picture_left(arg0->unk7) != 0) {
        Col c1 = D_8005B274;
        Col c2 = D_8005B130;

        gfx_draw_picture_at(menu_get_car_picture_left(D_8009B530[arg0->unk7]), 0x38, 0x89, &c1, 0);
        gfx_draw_picture_at(menu_get_car_picture_middle(D_8009B530[arg0->unk7]), 0x100, 0x89, &c1, 0);
        gfx_draw_picture_at(menu_get_car_picture_right(D_8009B530[arg0->unk7]), 0x1F4, 0x8C, &c2, 0);
    }
    {
        Rect r;
        s32 a, b, c;

        menu_get_car_ratings(car_get_base_model(D_8009B530[arg0->unk7]), &a, &b, &c);
        sprintf(D_80054B6C, D_8005B1C4, text_get_string(c + 0x16C));
        text_draw_string(1, D_80054B6C, 0x262, 0xF5, D_80091978, 0x14);
        bar(&r, text_get_string(0x16F), 0x1F4, 0x10C, a);
        bar(&r, text_get_string(0x170), 0x1F4, 0x12C, b);
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
}
